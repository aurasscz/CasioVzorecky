/* Test resice na PC: pro kazdy vzorec vygeneruje nahodne konzistentni
   hodnoty vsech velicin a pak postupne kazdou z nich "zapomene" a necha
   resic dopocitat. Spravna hodnota musi byt mezi nalezenymi resenimi. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../src/formulas.h"
#include "../src/solver.h"
#include "../src/units.h"
#include "../src/numfmt.h"

#define PI 3.14159265358979323846

static double rnd(void) { return rand() / (double)RAND_MAX; }

static double random_value(const var_t *v)
{
	switch(v->domain) {
	case F_A90:  return (5 + 80 * rnd()) * PI / 180;
	case F_A180: return (5 + 170 * rnd()) * PI / 180;
	}
	double mag = pow(10, -1 + 3 * rnd());
	if(v->dim == D_TEMP) mag = 250 + 200 * rnd();
	if(v->dim == D_RATIO) mag = 0.05 + 0.9 * rnd();
	if(v->dim == D_NONE) mag = 1 + 2 * rnd();
	if(v->domain == F_ANY && rnd() < 0.3) mag = -mag;
	return mag;
}

static int contains(const solution_t *s, double x)
{
	for(int i = 0; i < s->count; i++) {
		double m = fmax(fabs(x), fabs(s->roots[i]));
		if(fabs(x - s->roots[i]) <= 1e-6 * m + 1e-300) return 1;
	}
	return 0;
}

static int test_formula(const formula_t *f, int verbose)
{
	int fails = 0, checked = 0;
	for(int trial = 0; trial < 30; trial++) {
		double v[MAXV];
		/* vygeneruj konzistentni sadu: nahodne vse, pak dopocitej
		   nekterou velicinu */
		int ok = 0;
		for(int attempt = 0; attempt < 50 && !ok; attempt++) {
			for(int i = 0; i < f->nvars; i++)
				v[i] = random_value(&f->vars[i]);
			int dep = rand() % f->nvars;
			solution_t s;
			solve(f, dep, v, &s);
			if(s.count > 0 && !s.outside) {
				v[dep] = s.roots[rand() % s.count];
				ok = 1;
			}
		}
		if(!ok) continue;

		for(int i = 0; i < f->nvars; i++) {
			solution_t s;
			double truth = v[i];
			solve(f, i, v, &s);
			checked++;
			if(s.count == -1) continue; /* neurcito: v poradku */
			if(!contains(&s, truth)) {
				fails++;
				if(verbose) {
					printf("  FAIL %s: %s = %.10g, nalezeno %d:",
						f->expr, f->vars[i].sym, truth, s.count);
					for(int k = 0; k < s.count; k++)
						printf(" %.10g", s.roots[k]);
					printf("  [");
					for(int k = 0; k < f->nvars; k++)
						printf(" %s=%.6g", f->vars[k].sym, v[k]);
					printf(" ]\n");
				}
			}
		}
	}
	if(checked == 0) {
		printf("  NEPODARILO se vygenerovat data: %s\n", f->expr);
		return 1;
	}
	return fails;
}

static int test_static(void)
{
	int fails = 0;
	for(int c = 0; c < category_count; c++)
	for(int j = 0; j < categories[c].count; j++) {
		const formula_t *f = &categories[c].formulas[j];
		if(strlen(f->name) > 24) {
			printf("dlouhy nazev (%zu): %s\n", strlen(f->name), f->name);
			fails++;
		}
		for(int i = 0; i < f->nvars; i++) {
			const var_t *v = &f->vars[i];
			if(strlen(v->desc) > 21) {
				printf("dlouhy popis (%zu): %s.%s %s\n", strlen(v->desc),
					f->expr, v->sym, v->desc);
				fails++;
			}
			if(strlen(v->sym) > 4) {
				printf("dlouhy symbol: %s\n", v->sym);
				fails++;
			}
			if(v->unit >= dims[v->dim].count) {
				printf("spatna jednotka: %s.%s\n", f->expr, v->sym);
				fails++;
			}
			if(v->def) {
				double x;
				if(eval_expr(v->def, &x)) {
					printf("spatny default: %s.%s\n", f->expr, v->sym);
					fails++;
				}
			}
		}
	}
	for(int d = 0; d < D_COUNT; d++) {
		if(!dims[d].name || dims[d].count == 0) {
			printf("chybi rozmer %d\n", d);
			fails++;
			continue;
		}
		for(int u = 0; u < dims[d].count; u++)
			if(strlen(dims[d].units[u].name) > 6) {
				printf("dlouha jednotka %s\n", dims[d].units[u].name);
				fails++;
			}
	}
	return fails;
}

static int check_fmt(double x, int maxlen, const char *expect)
{
	char buf[32];
	fmt_num(x, 10, maxlen, buf);
	if(strcmp(buf, expect)) {
		printf("fmt_num(%.17g, %d) = '%s', ocekavano '%s'\n", x, maxlen,
			buf, expect);
		return 1;
	}
	return 0;
}

static int check_eval(const char *s, double expect)
{
	double x;
	if(eval_expr(s, &x) || fabs(x - expect) > 1e-12 * fabs(expect)) {
		printf("eval_expr('%s') selhalo (%.17g)\n", s, x);
		return 1;
	}
	return 0;
}

static int test_numfmt(void)
{
	int f = 0;
	f += check_fmt(0.1 + 0.2, 14, "0.3");
	f += check_fmt(12.5, 14, "12.5");
	f += check_fmt(-3, 14, "-3");
	f += check_fmt(1e10, 14, "1E10");
	f += check_fmt(123456789.0, 14, "123456789");
	f += check_fmt(1.602176634e-19, 16, "1.602176634E-19");
	f += check_fmt(1.602176634e-19, 14, "1.60217663E-19");
	f += check_fmt(0.00012345, 14, "0.00012345");
	f += check_fmt(0.000012345, 14, "1.2345E-5");
	f += check_fmt(2.0 / 3, 14, "0.6666666667");
	f += check_fmt(2.0 / 3, 8, "0.666667");
	f += check_fmt(9.999999999999, 14, "10");
	f += check_fmt(299792458, 6, "3E8");
	f += check_fmt(1.0 / 3.6, 14, "0.2777777778");

	f += check_eval("3E8", 3e8);
	f += check_eval("1.6E-19", 1.6e-19);
	f += check_eval("2*pi", 2 * PI);
	f += check_eval("2pi", 2 * PI);
	f += check_eval("(5+3)/2", 4);
	f += check_eval("-2^2", -4);
	f += check_eval("2^-1", 0.5);
	f += check_eval("sqrt(2", sqrt(2));
	f += check_eval("0.1", 0.1);
	f += check_eval("E3", 1000);
	f += check_eval("3(2+1)", 9);
	f += check_eval("1-2-3", -4);
	double x;
	if(!eval_expr("1+", &x)) { printf("'1+' melo selhat\n"); f++; }
	if(!eval_expr("", &x)) { printf("'' melo selhat\n"); f++; }
	if(!eval_expr("1/0", &x)) { printf("'1/0' melo selhat\n"); f++; }
	return f;
}

static const formula_t *find(const char *expr)
{
	for(int c = 0; c < category_count; c++)
	for(int j = 0; j < categories[c].count; j++)
		if(!strcmp(categories[c].formulas[j].expr, expr))
			return &categories[c].formulas[j];
	printf("vzorec %s nenalezen\n", expr);
	exit(1);
}

/* Konkretni priklady: ocekavany pocet reseni a hodnoty (v SI) */
static int example(const char *expr, int unk, const double *v, int count,
	double r0, double r1, int outside)
{
	const formula_t *f = find(expr);
	solution_t s;
	solve(f, unk, v, &s);
	int bad = (s.count != count) || (s.outside != outside);
	if(!bad && count >= 1 && fabs(s.roots[0] - r0) > 1e-9 * fabs(r0) + 1e-12)
		bad = 1;
	if(!bad && count >= 2 && fabs(s.roots[1] - r1) > 1e-9 * fabs(r1) + 1e-12)
		bad = 1;
	if(bad) {
		printf("PRIKLAD %s (%s): %d reseni%s:", expr, f->vars[unk].sym,
			s.count, s.outside ? " (mimo obor)" : "");
		for(int i = 0; i < s.count; i++) printf(" %.12g", s.roots[i]);
		printf("\n");
	}
	return bad;
}

static int test_examples(void)
{
	int f = 0;
	/* kvadraticka rovnice v t: dve kladna reseni 5 +- sqrt(15) */
	f += example("s=v0*t+a*t^2/2", 2, (double[]){10, 10, 0, -2}, 2,
		5 - sqrt(15), 5 + sqrt(15), 0);
	/* sikmy vrh: dva elevacni uhly */
	double a1 = 0.5 * asin(5 * 9.81 / 100);
	f += example("d=v0^2*sin(2al)/g", 2, (double[]){5, 10, 0, 9.81}, 2,
		a1, PI / 2 - a1, 0);
	/* maximalni dolet: dotykovy koren 45 stupnu */
	f += example("d=v0^2*sin(2al)/g", 2, (double[]){100 / 9.81, 10, 0, 9.81},
		1, PI / 4, 0, 0);
	/* dolet vetsi nez maximalni: zadne reseni */
	f += example("d=v0^2*sin(2al)/g", 2, (double[]){20, 10, 0, 9.81},
		0, 0, 0, 0);
	/* predmet v ohnisku: obraz v nekonecnu -> zadne reseni */
	f += example("1/a+1/a'=1/f", 1, (double[]){0.1, 0, 0.1}, 0, 0, 0, 0);
	/* spojka: a = 30 cm, f = 10 cm -> a' = 15 cm */
	f += example("1/a+1/a'=1/f", 1, (double[]){0.3, 0, 0.1}, 1, 0.15, 0, 0);
	/* predmet pred ohniskem: zdanlivy obraz a' = -20 cm */
	f += example("1/a+1/a'=1/f", 1, (double[]){0.05, 0, 0.1}, 1, -0.1, 0, 0);
	/* kalorimetr: 44 C */
	f += example("m1*c1*(t1-t)=m2*c2*(t-t2)", 6,
		(double[]){0.2, 4180, 353.15, 0.3, 4180, 293.15, 0}, 1, 317.15, 0, 0);
	/* zaporny cas -> reseni mimo obor */
	f += example("v=v0+a*t", 3, (double[]){5, 10, 2, 0}, 1, -2.5, 0, 1);
	/* v^2 = v0^2 + 2as: v = 0 (zastaveni) */
	f += example("v^2=v0^2+2*a*s", 0, (double[]){0, 10, -5, 10}, 1, 0, 0, 0);
	/* neurcito: Ek = 0, v = 0, hledame m */
	f += example("Ek=m*v^2/2", 1, (double[]){0, 0, 0}, -1, 0, 0, 0);
	/* Snell: 30 deg ze vzduchu do vody */
	f += example("n1*sin(a1)=n2*sin(a2)", 3,
		(double[]){1, PI / 6, 1.33, 0}, 1, asin(0.5 / 1.33), 0, 0);
	/* uplny odraz: zadne reseni */
	f += example("n1*sin(a1)=n2*sin(a2)", 3,
		(double[]){1.5, PI / 3, 1, 0}, 0, 0, 0, 0);
	/* foton 500 nm */
	f += example("E=h*c/lam", 0, (double[]){0, 500e-9}, 1,
		6.62607015e-34 * 299792458 / 500e-9, 0, 0);
	/* dve blizka reseni: t^2 - 2.1t + 1.1 = 0 -> 1 a 1.1 */
	f += example("s=v0*t+a*t^2/2", 2, (double[]){-1.1, -2.1, 0, 2}, 2,
		1.0, 1.1, 0);
	return f;
}

int main(int argc, char **argv)
{
	(void)argv;
	int verbose = (argc > 1);
	int fails = 0, total = 0;
	srand(argc > 2 ? atoi(argv[2]) : 12345);

	fails += test_static();
	fails += test_numfmt();

	fails += test_examples();

	for(int c = 0; c < category_count; c++) {
		printf("%s: %d vzorcu\n", categories[c].name, categories[c].count);
		for(int j = 0; j < categories[c].count; j++) {
			int r = test_formula(&categories[c].formulas[j], verbose);
			if(r) printf("  %s: %d chyb\n", categories[c].formulas[j].expr, r);
			fails += r;
			total++;
		}
	}
	printf("Celkem %d vzorcu, %d chyb\n", total, fails);
	return fails != 0;
}
