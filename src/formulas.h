#ifndef FORMULAS_H
#define FORMULAS_H

#include <stdint.h>

#define MAXV 7

/* Obor hodnot hledane veliciny (pro resic) */
enum {
	F_POS  = 0,     /* jen kladne hodnoty (vychozi) */
	F_NN   = 1,     /* kladne nebo nula */
	F_ANY  = 2,     /* libovolne znamenko */
	F_A90  = 3,     /* uhel 0..90 stupnu */
	F_A180 = 4,     /* uhel 0..180 stupnu */
};

typedef struct {
	const char *sym;     /* symbol, napr. "v0" */
	const char *desc;    /* popis (max. 21 znaku) */
	const char *def;     /* predvyplnena hodnota (nebo NULL) */
	uint8_t dim;         /* rozmer, viz units.h */
	uint8_t domain;      /* F_POS, F_ANY, ... */
	uint8_t unit;        /* vychozi jednotka */
} var_t;

/* Vzorec je zapsan jako rovnice L = R; funkce spocita obe strany
   ze vsech velicin v SI. */
typedef void (*eqfn_t)(const double *v, double *l, double *r);

typedef struct {
	const char *name;
	const char *expr;
	eqfn_t fn;
	int nvars;
	var_t vars[MAXV];
} formula_t;

typedef struct {
	const char *name;
	const formula_t *formulas;
	int count;
} category_t;

extern const category_t categories[];
extern const int category_count;

typedef struct {
	const char *sym;
	const char *desc;
	double value;
	const char *unit;
} constant_t;

extern const constant_t constants[];
extern const int constant_count;

#endif
