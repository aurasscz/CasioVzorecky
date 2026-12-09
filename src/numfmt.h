#ifndef NUMFMT_H
#define NUMFMT_H

/* Zapise cislo s nejvyse [sig] platnymi ciframi do [buf]. Pouzije
   desetinny zapis, nebo 1.234E-05, kdyz by cislo bylo prilis dlouhe.
   [maxlen] je maximalni delka vysledku (bez nuloveho znaku). */
void fmt_num(double x, int sig, int maxlen, char *buf);

/* Vyhodnoti vstup uzivatele (cislo nebo jednoduchy vyraz: + - * / ^,
   zavorky, E jako x10^, pi, sqrt). Vraci 0 pri uspechu. */
int eval_expr(const char *str, double *result);

#endif
