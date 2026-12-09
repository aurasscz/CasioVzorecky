/* Numericky resic: hledana velicina muze byt v rovnici kdekoli.

   Rovnice L = R se prevede na funkci g(x) = (L - R) / (|L| + |R|), ktera
   ma stejne koreny jako L - R, ale je omezena na <-1, 1>, takze se s ni
   dobre pracuje v celem rozsahu od 1e-40 do 1e40.

   1. Obor hledane veliciny se projde po hustem logaritmickem rastru
      (u uhlu po linearnim rastru).
   2. Kazda zmena znamenka mezi sousednimi body se zpresni Brentovou metodou.
   3. Lokalni minima |g| (dva blizke koreny nebo dotykovy koren, ktere
      rastr mezi body "preskoci") se dohledaji metodou zlateho rezu.
   4. Kazdy kandidat se overi dosazenim; tim se vyradi poly (napr. 1/x). */

#include <math.h>
#include "solver.h"

#define PI 3.14159265358979323846
#define VERIFY_TOL 1e-9

typedef struct {
	const formula_t *f;
	int unknown;
	double w[MAXV];
	solution_t *s;
	int zero_points;            /* body rastru, kde L == R presne */
	int valid_points;           /* body rastru, kde jde rovnici vycislit */
	int min_searches;
	int pending;                /* bod x2 je presny koren, ceka se, zda je
	                               izolovany (ne usek L == R kvuli
	                               zaokrouhleni, napr. 10 + 1e-20 == 10) */
	/* stav pruchodu rastrem */
	int n;                      /* pocet platnych predchozich bodu */
	double x1, g1, x2, g2;      /* predposledni a posledni bod */
} ctx_t;

static double geval(ctx_t *c, double x)
{
	double l, r;
	c->w[c->unknown] = x;
	c->f->fn(c->w, &l, &r);
	if(!isfinite(l) || !isfinite(r)) return NAN;
	double s = fabs(l) + fabs(r);
	if(s == 0) return 0;
	return (l - r) / s;
}

static void add_root(ctx_t *c, double x)
{
	double g = geval(c, x);
	if(!isfinite(g) || fabs(g) > VERIFY_TOL) return;
	if(x != 0 && fabs(x) < 1e-300) x = 0;

	solution_t *s = c->s;
	for(int i = 0; i < s->count; i++) {
		double r = s->roots[i];
		double m = fmax(fabs(x), fabs(r));
		if(fabs(x - r) <= 1e-7 * m) return;
	}
	if(s->count < MAXROOTS) s->roots[s->count++] = x;
}

/* Brentova metoda na intervalu [a,b], kde g(a) a g(b) maji opacna
   znamenka. */
static double brent(ctx_t *c, double a, double b, double fa, double fb)
{
	double cc = b, fc = fb, d = b - a, e = d;

	for(int iter = 0; iter < 200; iter++) {
		if((fb > 0 && fc > 0) || (fb < 0 && fc < 0)) {
			cc = a; fc = fa; e = d = b - a;
		}
		if(fabs(fc) < fabs(fb)) {
			a = b; b = cc; cc = a;
			fa = fb; fb = fc; fc = fa;
		}
		double tol = 4e-16 * fabs(b) + 1e-300;
		double xm = 0.5 * (cc - b);
		if(fabs(xm) <= tol || fb == 0) return b;

		if(fabs(e) >= tol && fabs(fa) > fabs(fb)) {
			double p, q, r, s = fb / fa;
			if(a == cc) {
				p = 2 * xm * s;
				q = 1 - s;
			}
			else {
				q = fa / fc;
				r = fb / fc;
				p = s * (2 * xm * q * (q - r) - (b - a) * (r - 1));
				q = (q - 1) * (r - 1) * (s - 1);
			}
			if(p > 0) q = -q;
			p = fabs(p);
			double m1 = 3 * xm * q - fabs(tol * q);
			double m2 = fabs(e * q);
			if(2 * p < (m1 < m2 ? m1 : m2)) {
				e = d;
				d = p / q;
			}
			else {
				d = xm;
				e = d;
			}
		}
		else {
			d = xm;
			e = d;
		}
		a = b;
		fa = fb;
		if(fabs(d) > tol) b += d;
		else b += (xm > 0 ? tol : -tol);
		fb = geval(c, b);
		if(!isfinite(fb)) return NAN;
	}
	return b;
}

/* Hledani minima funkce sgn*g na [a,b] zlatym rezem. Pokud funkce
   klesne pod nulu, vrati 1 a do *xm ulozi bod se zapornou hodnotou
   (tim vzniknou dve zavorky pro Brentovu metodu). Jinak vrati 0 a *xm je
   poloha minima. */
static int golden(ctx_t *c, double a, double b, double sgn, double *xm,
	double *gm)
{
	const double R = 0.6180339887498949;
	double x1 = b - R * (b - a), x2 = a + R * (b - a);
	double f1 = sgn * geval(c, x1), f2 = sgn * geval(c, x2);

	for(int i = 0; i < 120; i++) {
		if(f1 < 0) { *xm = x1; *gm = f1; return 1; }
		if(f2 < 0) { *xm = x2; *gm = f2; return 1; }
		if(!isfinite(f1) || !isfinite(f2)) break;
		if(fabs(b - a) <= 1e-15 * fmax(fabs(a), fabs(b))) break;
		if(f1 < f2) {
			b = x2; x2 = x1; f2 = f1;
			x1 = b - R * (b - a);
			f1 = sgn * geval(c, x1);
		}
		else {
			a = x1; x1 = x2; f1 = f2;
			x2 = a + R * (b - a);
			f2 = sgn * geval(c, x2);
		}
	}
	*xm = (f1 < f2) ? x1 : x2;
	*gm = (f1 < f2) ? f1 : f2;
	return 0;
}

static void bracket(ctx_t *c, double a, double b, double fa, double fb)
{
	double x = brent(c, a, b, fa, fb);
	if(isfinite(x)) add_root(c, x);
}

/* Hustsi vzorkovani intervalu (a,b): hleda dalsi zmeny znamenka, ktere
   muze zakryt presny koren v krajnim bode rastru (napr. koreny 1 a 1.1) */
static void probe(ctx_t *c, double a, double b)
{
	double xp = a, gp = 0;
	for(int k = 1; k < 32; k++) {
		double x = a + (b - a) * k / 32;
		double g = geval(c, x);
		if(!isfinite(g)) { gp = 0; continue; }
		if((gp < 0 && g > 0) || (gp > 0 && g < 0)) bracket(c, xp, x, gp, g);
		xp = x;
		gp = g;
	}
}

/* Zpracovani dalsiho bodu rastru */
static void step(ctx_t *c, double x)
{
	double g = geval(c, x);

	if(!isfinite(g)) {
		if(c->pending) add_root(c, c->x2);
		c->pending = 0;
		c->n = 0;
		return;
	}
	c->valid_points++;

	if(g == 0) {
		c->zero_points++;
		/* presny koren je platny jen jako izolovany bod */
		if(c->n == 0 || c->g2 != 0) c->pending = 1;
		else c->pending = 0;
		if(c->n >= 1 && c->g2 != 0) probe(c, c->x2, x);
	}
	else {
		if(c->pending) {
			add_root(c, c->x2);
			probe(c, c->x2, x);
		}
		c->pending = 0;
	}

	if(c->n >= 1 && ((c->g2 < 0 && g > 0) || (c->g2 > 0 && g < 0))) {
		bracket(c, c->x2, x, c->g2, g);
	}
	/* Lokalni minimum |g| bez zmeny znamenka */
	if(c->n >= 2 && c->min_searches < 40) {
		double s = (g > 0) ? 1 : -1;
		if(s * c->g1 > 0 && s * c->g2 > 0 && s * g > 0
		   && s * c->g2 < s * c->g1 && s * c->g2 < s * g) {
			double xm, gm;
			c->min_searches++;
			if(golden(c, c->x1, x, s, &xm, &gm)) {
				bracket(c, c->x1, xm, c->g1, s * gm);
				bracket(c, xm, x, s * gm, g);
			}
			else add_root(c, xm);
		}
	}

	c->x1 = c->x2; c->g1 = c->g2;
	c->x2 = x;     c->g2 = g;
	if(c->n < 2) c->n++;
}

#define LOGSTEPS 400   /* 10^-40 .. 10^40 po 0.1 dekady */

/* Konec souvisleho pruchodu rastrem */
static void finish(ctx_t *c)
{
	if(c->pending) add_root(c, c->x2);
	c->pending = 0;
	c->n = 0;
}

/* Body rastru se pocitaji nasobenim (pow() je na kalkulacce pomale) */
#define GRID_RATIO 1.2589254117941673   /* 10^0.1 */

static void scan_negative(ctx_t *c)
{
	double x = -1e40;
	for(int k = 0; k <= 2 * LOGSTEPS; k++, x /= GRID_RATIO)
		step(c, x);
}

static void scan_positive(ctx_t *c)
{
	double x = 1e-40;
	for(int k = 0; k <= 2 * LOGSTEPS; k++, x *= GRID_RATIO)
		step(c, x);
	finish(c);
}

static void scan_angle(ctx_t *c, double max, int n)
{
	for(int i = 0; i <= n; i++)
		step(c, max * i / n);
	finish(c);
}

/* Rovnice plati (skoro) vsude -> velicinu nelze urcit */
static int undetermined(ctx_t *c)
{
	return c->zero_points > 3 && c->zero_points * 5 >= c->valid_points * 4;
}

static void sort_roots(solution_t *s)
{
	for(int i = 1; i < s->count; i++)
		for(int j = i; j > 0 && s->roots[j] < s->roots[j-1]; j--) {
			double t = s->roots[j];
			s->roots[j] = s->roots[j-1];
			s->roots[j-1] = t;
		}
}

void solve(const formula_t *f, int unknown, const double *v, solution_t *s)
{
	ctx_t c;
	c.f = f;
	c.unknown = unknown;
	for(int i = 0; i < f->nvars; i++) c.w[i] = v[i];
	c.s = s;
	c.zero_points = 0;
	c.valid_points = 0;
	c.min_searches = 0;
	c.pending = 0;
	c.n = 0;

	s->count = 0;
	s->outside = 0;

	switch(f->vars[unknown].domain) {
	case F_A90:
		scan_angle(&c, PI / 2, 360);
		break;
	case F_A180:
		scan_angle(&c, PI, 720);
		break;
	case F_ANY:
		scan_negative(&c);
		step(&c, 0);
		scan_positive(&c);
		break;
	case F_NN:
		step(&c, 0);
		scan_positive(&c);
		break;
	default:
		scan_positive(&c);
		break;
	}

	if(undetermined(&c)) {
		s->count = -1;
		return;
	}

	/* Nic v ocekavanem oboru: zkusime zaporne hodnoty, at uzivatel
	   vidi, ze ma nejspis chybu ve znamenku nebo v zadani */
	int dom = f->vars[unknown].domain;
	if(s->count == 0 && (dom == F_POS || dom == F_NN)) {
		c.n = 0;
		c.zero_points = c.valid_points = 0;
		scan_negative(&c);
		finish(&c);
		if(undetermined(&c)) {
			s->count = -1;
			return;
		}
		if(s->count > 0) s->outside = 1;
	}

	sort_roots(s);
}
