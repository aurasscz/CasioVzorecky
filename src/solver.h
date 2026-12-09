#ifndef SOLVER_H
#define SOLVER_H

#include "formulas.h"

#define MAXROOTS 4

typedef struct {
	int count;              /* pocet nalezenych reseni */
	double roots[MAXROOTS]; /* reseni v SI, vzestupne */
	int outside;            /* 1 = reseni lezi mimo ocekavany obor
	                           (napr. zaporny cas) */
} solution_t;

/* Najde vsechny hodnoty v[unknown] (v SI), pro ktere plati rovnice
   vzorce [f]. Ostatni prvky v[] musi byt vyplnene (v SI). */
void solve(const formula_t *f, int unknown, const double *v, solution_t *s);

#endif
