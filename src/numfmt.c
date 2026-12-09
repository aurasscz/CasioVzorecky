#include <math.h>
#include <string.h>
#include "numfmt.h"

/*---------------------------------------------------------------------------
  Formatovani
---------------------------------------------------------------------------*/

static char *put_int(char *p, int n)
{
	char tmp[12];
	int len = 0;
	if(n < 0) { *p++ = '-'; n = -n; }
	do { tmp[len++] = '0' + n % 10; n /= 10; } while(n);
	while(len) *p++ = tmp[--len];
	return p;
}

/* Rozlozi |x| na [sig] cifer a desitkovy exponent: |x| ~ 0.d1d2d3... * 10^(e+1)
   tj. prvni cifra ma rad e. */
static void digits(double x, int sig, char *d, int *exp10)
{
	int e = (int)floor(log10(x));
	double m = x / pow(10.0, e);
	/* korekce chyb log10 */
	if(m >= 10) { m /= 10; e++; }
	if(m < 1) { m *= 10; e--; }

	/* zaokrouhleni na sig cifer pres cele cislo */
	double scaled = floor(m * pow(10.0, sig - 1) + 0.5);
	if(scaled >= pow(10.0, sig)) {
		scaled /= 10;
		e++;
	}
	for(int i = sig - 1; i >= 0; i--) {
		double q = floor(scaled / 10);
		d[i] = '0' + (int)(scaled - q * 10);
		scaled = q;
	}
	*exp10 = e;
}

static void fmt_sig(double x, int sig, int force_sci, char *buf)
{
	char d[20] = { 0 };
	int e;
	char *p = buf;

	if(x < 0) { *p++ = '-'; x = -x; }
	digits(x, sig, d, &e);

	/* posledni platna (nenulova) cifra */
	int last = sig - 1;
	while(last > 0 && d[last] == '0') last--;

	if(!force_sci && e >= 0 && e < sig) {
		/* d0 d1 ... de . d(e+1) ... */
		for(int i = 0; i <= e; i++) *p++ = d[i];
		if(last > e) {
			*p++ = '.';
			for(int i = e + 1; i <= last; i++) *p++ = d[i];
		}
	}
	else if(!force_sci && e < 0 && e >= -4) {
		*p++ = '0';
		*p++ = '.';
		for(int i = -1; i > e; i--) *p++ = '0';
		for(int i = 0; i <= last; i++) *p++ = d[i];
	}
	else {
		*p++ = d[0];
		if(last > 0) {
			*p++ = '.';
			for(int i = 1; i <= last; i++) *p++ = d[i];
		}
		*p++ = 'E';
		p = put_int(p, e);
	}
	*p = 0;
}

void fmt_num(double x, int sig, int maxlen, char *buf)
{
	if(isnan(x)) { strcpy(buf, "chyba"); return; }
	if(isinf(x)) { strcpy(buf, x > 0 ? "inf" : "-inf"); return; }
	if(x == 0) { strcpy(buf, "0"); return; }

	for(int s = sig; s >= 1; s--) {
		fmt_sig(x, s, 0, buf);
		if((int)strlen(buf) <= maxlen) return;
		fmt_sig(x, s, 1, buf);
		if((int)strlen(buf) <= maxlen) return;
	}
}

/*---------------------------------------------------------------------------
  Vyhodnoceni vyrazu (rekurzivni sestup)
---------------------------------------------------------------------------*/

typedef struct {
	const char *s;
	int err;
} parser_t;

static double p_expr(parser_t *p);

static int starts(parser_t *p, const char *word)
{
	int n = strlen(word);
	if(strncmp(p->s, word, n)) return 0;
	p->s += n;
	return 1;
}

static double p_number(parser_t *p)
{
	/* cifry se scitaji jako cele cislo a az nakonec se deli mocninou
	   deseti, aby napr. 0.1 vyslo co nejpresneji */
	double v = 0;
	int any = 0, decimals = 0, extra = 0;
	while(*p->s >= '0' && *p->s <= '9') {
		if(v < 1e17) v = v * 10 + (*p->s - '0');
		else extra++;
		p->s++;
		any = 1;
	}
	if(*p->s == '.') {
		p->s++;
		while(*p->s >= '0' && *p->s <= '9') {
			if(v < 1e17) {
				v = v * 10 + (*p->s - '0');
				decimals++;
			}
			p->s++;
			any = 1;
		}
	}
	decimals -= extra;
	if(decimals > 0) v /= pow(10.0, decimals);
	else if(decimals < 0) v *= pow(10.0, -decimals);
	if(*p->s == 'E') {
		/* "E5" bez mantisy znamena 1E5, jako na Casiu */
		if(!any) v = 1;
		any = 1;
		p->s++;
		int neg = 0, ex = 0, digits = 0;
		if(*p->s == '-') { neg = 1; p->s++; }
		else if(*p->s == '+') p->s++;
		while(*p->s >= '0' && *p->s <= '9') {
			ex = ex * 10 + (*p->s++ - '0');
			digits++;
		}
		if(!digits) p->err = 1;
		v *= pow(10.0, neg ? -ex : ex);
	}
	if(!any) p->err = 1;
	return v;
}

static double p_primary(parser_t *p)
{
	if(*p->s == '(') {
		p->s++;
		double v = p_expr(p);
		if(*p->s == ')') p->s++;   /* chybejici ")" na konci tolerujeme */
		else if(*p->s) p->err = 1;
		return v;
	}
	if(starts(p, "pi")) return 3.14159265358979323846;
	if(starts(p, "sqrt(")) {
		double v = p_expr(p);
		if(*p->s == ')') p->s++;
		else if(*p->s) p->err = 1;
		return sqrt(v);
	}
	if((*p->s >= '0' && *p->s <= '9') || *p->s == '.' || *p->s == 'E')
		return p_number(p);
	p->err = 1;
	return 0;
}

static double p_unary(parser_t *p);

static double p_power(parser_t *p)
{
	double v = p_primary(p);
	if(*p->s == '^') {
		p->s++;
		double ex = p_unary(p);   /* mocnina je zprava asociativni */
		v = pow(v, ex);
	}
	return v;
}

static double p_unary(parser_t *p)
{
	if(*p->s == '-') { p->s++; return -p_unary(p); }
	if(*p->s == '+') { p->s++; return p_unary(p); }
	return p_power(p);
}

static double p_term(parser_t *p)
{
	double v = p_unary(p);
	while(!p->err) {
		char c = *p->s;
		if(c == '*') { p->s++; v *= p_unary(p); }
		else if(c == '/') { p->s++; v /= p_unary(p); }
		/* implicitni nasobeni: 2pi, 3(4+5), 2sqrt(3) */
		else if(c == '(' || c == 'p' || c == 's') v *= p_unary(p);
		else break;
	}
	return v;
}

static double p_expr(parser_t *p)
{
	double v = p_term(p);
	while(!p->err) {
		if(*p->s == '+') { p->s++; v += p_term(p); }
		else if(*p->s == '-') { p->s++; v -= p_term(p); }
		else break;
	}
	return v;
}

int eval_expr(const char *str, double *result)
{
	parser_t p = { str, 0 };
	if(!*str) return 1;
	double v = p_expr(&p);
	if(p.err || *p.s) return 1;
	if(!isfinite(v)) return 1;
	*result = v;
	return 0;
}
