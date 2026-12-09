#include <math.h>
#include "formulas.h"
#include "units.h"

#define N(a) (int)(sizeof(a) / sizeof((a)[0]))

/* Fyzikalni konstanty (SI) */
#define PI     3.14159265358979323846
#define KAPPA  6.6743e-11          /* gravitacni konstanta */
#define K_E    8.9875517923e9      /* 1/(4 pi eps0) */
#define EPS0   8.8541878128e-12
#define C_L    299792458.0
#define H_PL   6.62607015e-34
#define R_GAS  8.314462618
#define N_A    6.02214076e23

/* Veliciny vzorce jsou v poli v[] v poradi, v jakem jsou uvedeny */
#define A v[0]
#define B v[1]
#define C v[2]
#define D v[3]
#define E v[4]
#define F v[5]
#define G v[6]

#define EQ(fn, L, R) \
	static void fn(const double *v, double *l, double *r) \
	{ (void)v; *l = (L); *r = (R); }

/* V(symbol, popis, rozmer, obor, vychozi jednotka, predvyplneno) */
#define V(s, d, dim, dom, u, def) { s, d, def, dim, dom, u }
#define FORMULA(name, expr, fn, ...) \
	{ name, expr, fn, N(((var_t[]){ __VA_ARGS__ })), { __VA_ARGS__ } }

/* Casto pouzivane veliciny */
#define VG     V("g",  "tihove zrychleni",   D_ACC, F_POS, 0, "9.81")
#define VT(s)  V(s,    "cas",                D_TIME, F_POS, 0, 0)

/* Indexy jednotek, ktere nejsou vychozi */
#define U_C     1   /* stupne Celsia v D_TEMP */
#define U_MM2   3   /* mm2 v D_AREA */
#define U_NM    6   /* nm v D_LEN */
#define U_UM    5   /* um v D_LEN */
#define U_CM    3   /* cm v D_LEN */
#define U_EV    7   /* eV v D_ENERGY */
#define U_KJKG  1   /* kJ/kg v D_LATENT */
#define U_GMOL  1   /* g/mol v D_MOLAR */
#define U_KWH   6   /* kWh v D_ENERGY */

/*=========================================================================*/
/* Kinematika                                                              */
/*=========================================================================*/

EQ(k_rovnom,    A, B / C)
EQ(k_rychl,     A, B + C * D)
EQ(k_draha,     A, B * C + D * C * C / 2)
EQ(k_bezcasu,   A * A, B * B + 2 * C * D)
EQ(k_prumer,    A, (B + C) * D / 2)
EQ(k_padh,      A, B * C * C / 2)
EQ(k_padv,      A, B * C)
EQ(k_dopad,     A, sqrt(2 * B * C))
EQ(k_svisly,    A, B * B / (2 * C))
EQ(k_vodor,     A, B * sqrt(2 * C / D))
EQ(k_sikmyd,    A, B * B * sin(2 * C) / D)
EQ(k_sikmyh,    A, B * B * sin(C) * sin(C) / (2 * D))
EQ(k_obvod,     A, 2 * PI * B / C)
EQ(k_uhlova,    A, 2 * PI * B)
EQ(k_perioda,   A, 1 / B)
EQ(k_vomr,      A, B * C)
EQ(k_dostr,     A, B * B / C)
EQ(k_dostrom,   A, B * B * C)

static const formula_t f_kinematika[] = {
	FORMULA("Rovnomerny pohyb", "v=s/t", k_rovnom,
		V("v", "rychlost", D_VEL, F_ANY, 0, 0),
		V("s", "draha", D_LEN, F_ANY, 0, 0),
		VT("t")),
	FORMULA("Rychlost (rovn.zrychl)", "v=v0+a*t", k_rychl,
		V("v", "konecna rychlost", D_VEL, F_ANY, 0, 0),
		V("v0", "pocatecni rychlost", D_VEL, F_ANY, 0, 0),
		V("a", "zrychleni", D_ACC, F_ANY, 0, 0),
		VT("t")),
	FORMULA("Draha (rovn.zrychl)", "s=v0*t+a*t^2/2", k_draha,
		V("s", "draha", D_LEN, F_ANY, 0, 0),
		V("v0", "pocatecni rychlost", D_VEL, F_ANY, 0, 0),
		VT("t"),
		V("a", "zrychleni", D_ACC, F_ANY, 0, 0)),
	FORMULA("Pohyb bez casu", "v^2=v0^2+2*a*s", k_bezcasu,
		V("v", "konecna rychlost", D_VEL, F_NN, 0, 0),
		V("v0", "pocatecni rychlost", D_VEL, F_NN, 0, 0),
		V("a", "zrychleni", D_ACC, F_ANY, 0, 0),
		V("s", "draha", D_LEN, F_ANY, 0, 0)),
	FORMULA("Draha z rychlosti", "s=(v0+v)*t/2", k_prumer,
		V("s", "draha", D_LEN, F_ANY, 0, 0),
		V("v0", "pocatecni rychlost", D_VEL, F_ANY, 0, 0),
		V("v", "konecna rychlost", D_VEL, F_ANY, 0, 0),
		VT("t")),
	FORMULA("Volny pad - draha", "h=g*t^2/2", k_padh,
		V("h", "vyska (draha)", D_LEN, F_NN, 0, 0),
		VG, VT("t")),
	FORMULA("Volny pad - rychlost", "v=g*t", k_padv,
		V("v", "rychlost", D_VEL, F_NN, 0, 0),
		VG, VT("t")),
	FORMULA("Rychlost dopadu", "v=sqrt(2*g*h)", k_dopad,
		V("v", "rychlost dopadu", D_VEL, F_NN, 0, 0),
		VG,
		V("h", "vyska", D_LEN, F_NN, 0, 0)),
	FORMULA("Svisly vrh - max.vyska", "h=v0^2/(2*g)", k_svisly,
		V("h", "max. vyska", D_LEN, F_NN, 0, 0),
		V("v0", "pocatecni rychlost", D_VEL, F_NN, 0, 0),
		VG),
	FORMULA("Vodorovny vrh - dolet", "d=v0*sqrt(2*h/g)", k_vodor,
		V("d", "dolet", D_LEN, F_NN, 0, 0),
		V("v0", "pocatecni rychlost", D_VEL, F_NN, 0, 0),
		V("h", "vyska", D_LEN, F_POS, 0, 0),
		VG),
	FORMULA("Sikmy vrh - dolet", "d=v0^2*sin(2al)/g", k_sikmyd,
		V("d", "dolet", D_LEN, F_NN, 0, 0),
		V("v0", "pocatecni rychlost", D_VEL, F_NN, 0, 0),
		V("al", "elevacni uhel", D_ANGLE, F_A90, 0, 0),
		VG),
	FORMULA("Sikmy vrh - max.vyska", "h=v0^2*sin(al)^2/(2g)", k_sikmyh,
		V("h", "max. vyska", D_LEN, F_NN, 0, 0),
		V("v0", "pocatecni rychlost", D_VEL, F_NN, 0, 0),
		V("al", "elevacni uhel", D_ANGLE, F_A90, 0, 0),
		VG),
	FORMULA("Obvodova rychlost", "v=2*pi*r/T", k_obvod,
		V("v", "obvodova rychlost", D_VEL, F_POS, 0, 0),
		V("r", "polomer", D_LEN, F_POS, 0, 0),
		V("T", "perioda", D_TIME, F_POS, 0, 0)),
	FORMULA("Uhlova rychlost", "om=2*pi*f", k_uhlova,
		V("om", "uhlova rychlost", D_ANGVEL, F_POS, 0, 0),
		V("f", "frekvence", D_FREQ, F_POS, 0, 0)),
	FORMULA("Perioda a frekvence", "f=1/T", k_perioda,
		V("f", "frekvence", D_FREQ, F_POS, 0, 0),
		V("T", "perioda", D_TIME, F_POS, 0, 0)),
	FORMULA("Obvodova a uhlova rychl.", "v=om*r", k_vomr,
		V("v", "obvodova rychlost", D_VEL, F_POS, 0, 0),
		V("om", "uhlova rychlost", D_ANGVEL, F_POS, 0, 0),
		V("r", "polomer", D_LEN, F_POS, 0, 0)),
	FORMULA("Dostredive zrychleni", "a=v^2/r", k_dostr,
		V("a", "dostredive zrychleni", D_ACC, F_POS, 0, 0),
		V("v", "obvodova rychlost", D_VEL, F_POS, 0, 0),
		V("r", "polomer", D_LEN, F_POS, 0, 0)),
	FORMULA("Dostred. zrychleni (om)", "a=om^2*r", k_dostrom,
		V("a", "dostredive zrychleni", D_ACC, F_POS, 0, 0),
		V("om", "uhlova rychlost", D_ANGVEL, F_POS, 0, 0),
		V("r", "polomer", D_LEN, F_POS, 0, 0)),
};

/*=========================================================================*/
/* Dynamika                                                                */
/*=========================================================================*/

EQ(d_newton,    A, B * C)
EQ(d_tiha,      A, B * C)
EQ(d_hybnost,   A, B * C)
EQ(d_impuls,    A * B, C * (D - E))
EQ(d_zachov,    A * B + C * D, (A + C) * E)
EQ(d_treni,     A, B * C)
EQ(d_naklon,    A, B * (sin(C) - D * cos(C)))
EQ(d_dostred,   A, B * C * C / D)
EQ(d_gravit,    A, KAPPA * B * C / (D * D))
EQ(d_gzrych,    A, KAPPA * B / (C * C))
EQ(d_kruhova,   A, sqrt(KAPPA * B / C))
EQ(d_hooke,     A, B * C)
EQ(d_ek,        A, B * C * C / 2)
EQ(d_ep,        A, B * C * D)
EQ(d_epruz,     A, B * C * C / 2)
EQ(d_prace,     A, B * C * cos(D))
EQ(d_vykon,     A, B / C)
EQ(d_vykonv,    A, B * C)
EQ(d_ucinnost,  A, B / C)
EQ(d_moment,    A, B * C)
EQ(d_tlak,      A, B / C)
EQ(d_hydro,     A, B * C * D)
EQ(d_vztlak,    A, B * C * D)
EQ(d_hustota,   A, B / C)
EQ(d_kontin,    A * B, C * D)
EQ(d_lis,       A / B, C / D)
EQ(d_kyvadlo,   A, 2 * PI * sqrt(B / C))
EQ(d_oscil,     A, 2 * PI * sqrt(B / C))

static const formula_t f_dynamika[] = {
	FORMULA("2. Newtonuv zakon", "F=m*a", d_newton,
		V("F", "vysledna sila", D_FORCE, F_ANY, 0, 0),
		V("m", "hmotnost", D_MASS, F_POS, 0, 0),
		V("a", "zrychleni", D_ACC, F_ANY, 0, 0)),
	FORMULA("Tihova sila", "FG=m*g", d_tiha,
		V("FG", "tihova sila", D_FORCE, F_POS, 0, 0),
		V("m", "hmotnost", D_MASS, F_POS, 0, 0),
		VG),
	FORMULA("Hybnost", "p=m*v", d_hybnost,
		V("p", "hybnost", D_MOMENTUM, F_ANY, 0, 0),
		V("m", "hmotnost", D_MASS, F_POS, 0, 0),
		V("v", "rychlost", D_VEL, F_ANY, 0, 0)),
	FORMULA("Impuls sily", "F*t=m*(v-v0)", d_impuls,
		V("F", "sila", D_FORCE, F_ANY, 0, 0),
		VT("t"),
		V("m", "hmotnost", D_MASS, F_POS, 0, 0),
		V("v", "konecna rychlost", D_VEL, F_ANY, 0, 0),
		V("v0", "pocatecni rychlost", D_VEL, F_ANY, 0, 0)),
	FORMULA("Zachovani hybnosti", "m1*v1+m2*v2=(m1+m2)*v", d_zachov,
		V("m1", "hmotnost 1. telesa", D_MASS, F_POS, 0, 0),
		V("v1", "rychlost 1. telesa", D_VEL, F_ANY, 0, 0),
		V("m2", "hmotnost 2. telesa", D_MASS, F_POS, 0, 0),
		V("v2", "rychlost 2. telesa", D_VEL, F_ANY, 0, 0),
		V("v", "spolecna rychlost", D_VEL, F_ANY, 0, 0)),
	FORMULA("Treci sila", "Ft=f*Fn", d_treni,
		V("Ft", "treci sila", D_FORCE, F_NN, 0, 0),
		V("f", "soucinitel treni", D_NONE, F_NN, 0, 0),
		V("Fn", "normalova sila", D_FORCE, F_POS, 0, 0)),
	FORMULA("Naklonena rovina", "a=g*(sin(al)-f*cos(al))", d_naklon,
		V("a", "zrychleni", D_ACC, F_ANY, 0, 0),
		VG,
		V("al", "sklon roviny", D_ANGLE, F_A90, 0, 0),
		V("f", "soucinitel treni", D_NONE, F_NN, 0, 0)),
	FORMULA("Dostrediva sila", "F=m*v^2/r", d_dostred,
		V("F", "dostrediva sila", D_FORCE, F_POS, 0, 0),
		V("m", "hmotnost", D_MASS, F_POS, 0, 0),
		V("v", "rychlost", D_VEL, F_POS, 0, 0),
		V("r", "polomer", D_LEN, F_POS, 0, 0)),
	FORMULA("Gravitacni zakon", "F=kap*m1*m2/r^2", d_gravit,
		V("F", "gravitacni sila", D_FORCE, F_POS, 0, 0),
		V("m1", "hmotnost 1. telesa", D_MASS, F_POS, 0, 0),
		V("m2", "hmotnost 2. telesa", D_MASS, F_POS, 0, 0),
		V("r", "vzdalenost stredu", D_LEN, F_POS, 0, 0)),
	FORMULA("Gravitacni zrychleni", "g=kap*M/r^2", d_gzrych,
		V("g", "gravitacni zrychleni", D_ACC, F_POS, 0, 0),
		V("M", "hmotnost telesa", D_MASS, F_POS, 0, 0),
		V("r", "vzdalenost od stredu", D_LEN, F_POS, 0, 0)),
	FORMULA("Kruhova rychlost", "v=sqrt(kap*M/r)", d_kruhova,
		V("v", "kruhova rychlost", D_VEL, F_POS, 0, 0),
		V("M", "hmotnost centr.telesa", D_MASS, F_POS, 0, 0),
		V("r", "polomer drahy", D_LEN, F_POS, 0, 0)),
	FORMULA("Hookuv zakon", "F=k*x", d_hooke,
		V("F", "sila", D_FORCE, F_ANY, 0, 0),
		V("k", "tuhost pruziny", D_SPRING, F_POS, 0, 0),
		V("x", "prodlouzeni", D_LEN, F_ANY, 0, 0)),
	FORMULA("Kineticka energie", "Ek=m*v^2/2", d_ek,
		V("Ek", "kineticka energie", D_ENERGY, F_NN, 0, 0),
		V("m", "hmotnost", D_MASS, F_POS, 0, 0),
		V("v", "rychlost", D_VEL, F_NN, 0, 0)),
	FORMULA("Potencialni energie", "Ep=m*g*h", d_ep,
		V("Ep", "potencialni energie", D_ENERGY, F_ANY, 0, 0),
		V("m", "hmotnost", D_MASS, F_POS, 0, 0),
		VG,
		V("h", "vyska", D_LEN, F_ANY, 0, 0)),
	FORMULA("Energie pruziny", "Ep=k*x^2/2", d_epruz,
		V("Ep", "energie pruznosti", D_ENERGY, F_NN, 0, 0),
		V("k", "tuhost pruziny", D_SPRING, F_POS, 0, 0),
		V("x", "prodlouzeni", D_LEN, F_NN, 0, 0)),
	FORMULA("Mechanicka prace", "W=F*s*cos(al)", d_prace,
		V("W", "prace", D_ENERGY, F_ANY, 0, 0),
		V("F", "sila", D_FORCE, F_POS, 0, 0),
		V("s", "draha", D_LEN, F_POS, 0, 0),
		V("al", "uhel sily a drahy", D_ANGLE, F_A180, 0, "0")),
	FORMULA("Vykon", "P=W/t", d_vykon,
		V("P", "vykon", D_POWER, F_ANY, 0, 0),
		V("W", "prace", D_ENERGY, F_ANY, 0, 0),
		VT("t")),
	FORMULA("Vykon a rychlost", "P=F*v", d_vykonv,
		V("P", "vykon", D_POWER, F_ANY, 0, 0),
		V("F", "sila", D_FORCE, F_ANY, 0, 0),
		V("v", "rychlost", D_VEL, F_ANY, 0, 0)),
	FORMULA("Ucinnost", "eta=P/P0", d_ucinnost,
		V("eta", "ucinnost", D_RATIO, F_POS, 0, 0),
		V("P", "vykon", D_POWER, F_POS, 0, 0),
		V("P0", "prikon", D_POWER, F_POS, 0, 0)),
	FORMULA("Moment sily", "M=F*r", d_moment,
		V("M", "moment sily", D_TORQUE, F_ANY, 0, 0),
		V("F", "sila", D_FORCE, F_ANY, 0, 0),
		V("r", "rameno sily", D_LEN, F_POS, 0, 0)),
	FORMULA("Tlak", "p=F/S", d_tlak,
		V("p", "tlak", D_PRESS, F_POS, 0, 0),
		V("F", "tlakova sila", D_FORCE, F_POS, 0, 0),
		V("S", "obsah plochy", D_AREA, F_POS, 0, 0)),
	FORMULA("Hydrostaticky tlak", "p=rho*g*h", d_hydro,
		V("p", "hydrostaticky tlak", D_PRESS, F_NN, 0, 0),
		V("rho", "hustota kapaliny", D_DENS, F_POS, 0, 0),
		VG,
		V("h", "hloubka", D_LEN, F_NN, 0, 0)),
	FORMULA("Vztlakova sila", "Fvz=rho*V*g", d_vztlak,
		V("Fvz", "vztlakova sila", D_FORCE, F_POS, 0, 0),
		V("rho", "hustota kapaliny", D_DENS, F_POS, 0, 0),
		V("V", "ponoreny objem", D_VOL, F_POS, 0, 0),
		VG),
	FORMULA("Hustota", "rho=m/V", d_hustota,
		V("rho", "hustota", D_DENS, F_POS, 0, 0),
		V("m", "hmotnost", D_MASS, F_POS, 0, 0),
		V("V", "objem", D_VOL, F_POS, 0, 0)),
	FORMULA("Rovnice kontinuity", "S1*v1=S2*v2", d_kontin,
		V("S1", "prurez 1", D_AREA, F_POS, 0, 0),
		V("v1", "rychlost 1", D_VEL, F_POS, 0, 0),
		V("S2", "prurez 2", D_AREA, F_POS, 0, 0),
		V("v2", "rychlost 2", D_VEL, F_POS, 0, 0)),
	FORMULA("Hydraulicky lis", "F1/S1=F2/S2", d_lis,
		V("F1", "sila na 1. pist", D_FORCE, F_POS, 0, 0),
		V("S1", "obsah 1. pistu", D_AREA, F_POS, 0, 0),
		V("F2", "sila na 2. pist", D_FORCE, F_POS, 0, 0),
		V("S2", "obsah 2. pistu", D_AREA, F_POS, 0, 0)),
	FORMULA("Matematicke kyvadlo", "T=2*pi*sqrt(l/g)", d_kyvadlo,
		V("T", "perioda", D_TIME, F_POS, 0, 0),
		V("l", "delka zaveru", D_LEN, F_POS, 0, 0),
		VG),
	FORMULA("Pruzinovy oscilator", "T=2*pi*sqrt(m/k)", d_oscil,
		V("T", "perioda", D_TIME, F_POS, 0, 0),
		V("m", "hmotnost", D_MASS, F_POS, 0, 0),
		V("k", "tuhost pruziny", D_SPRING, F_POS, 0, 0)),
};

/*=========================================================================*/
/* Elektrina a magnetismus                                                 */
/*=========================================================================*/

EQ(e_ohm,       A, B * C)
EQ(e_proud,     A, B / C)
EQ(e_vykon,     A, B * C)
EQ(e_vykonri,   A, B * C * C)
EQ(e_vykonur,   A, B * B / C)
EQ(e_prace,     A, B * C * D)
EQ(e_odpor,     A, B * C / D)
EQ(e_odporT,    A, B * (1 + C * D))
EQ(e_serie,     A, B + C + D)
EQ(e_paral,     1 / A, 1 / B + 1 / C)
EQ(e_coulomb,   A, K_E * B * C / (D * D))
EQ(e_intenz,    A, B / C)
EQ(e_bodove,    A, K_E * B / (C * C))
EQ(e_homog,     A, B / C)
EQ(e_kapac,     A, B / C)
EQ(e_desk,      A, EPS0 * B * C / D)
EQ(e_ekond,     A, B * C * C / 2)
EQ(e_cserie,    1 / A, 1 / B + 1 / C)
EQ(e_cparal,    A, B + C)
EQ(e_svork,     A, B - C * D)
EQ(e_obvod,     A, B / (C + D))
EQ(e_silavod,   A, B * C * D * sin(E))
EQ(e_lorentz,   A, B * C * D * sin(E))
EQ(e_indpohyb,  A, B * C * D)
EQ(e_faraday,   A, B * C / D)
EQ(e_transf,    A / B, C / D)
EQ(e_ecivky,    A, B * C * C / 2)
EQ(e_thomson,   A, 1 / (2 * PI * sqrt(B * C)))
EQ(e_xl,        A, 2 * PI * B * C)
EQ(e_xc,        A, 1 / (2 * PI * B * C))
EQ(e_ef,        A, B / sqrt(2))
EQ(e_elyza,     A, B * C * D)

static const formula_t f_elektrina[] = {
	FORMULA("Ohmuv zakon", "U=R*I", e_ohm,
		V("U", "napeti", D_VOLT, F_ANY, 0, 0),
		V("R", "odpor", D_RES, F_POS, 0, 0),
		V("I", "proud", D_CURR, F_ANY, 0, 0)),
	FORMULA("Elektricky proud", "I=Q/t", e_proud,
		V("I", "proud", D_CURR, F_ANY, 0, 0),
		V("Q", "naboj", D_CHARGE, F_ANY, 0, 0),
		VT("t")),
	FORMULA("Elektricky vykon", "P=U*I", e_vykon,
		V("P", "vykon", D_POWER, F_ANY, 0, 0),
		V("U", "napeti", D_VOLT, F_ANY, 0, 0),
		V("I", "proud", D_CURR, F_ANY, 0, 0)),
	FORMULA("Vykon z proudu", "P=R*I^2", e_vykonri,
		V("P", "vykon", D_POWER, F_NN, 0, 0),
		V("R", "odpor", D_RES, F_POS, 0, 0),
		V("I", "proud", D_CURR, F_NN, 0, 0)),
	FORMULA("Vykon z napeti", "P=U^2/R", e_vykonur,
		V("P", "vykon", D_POWER, F_NN, 0, 0),
		V("U", "napeti", D_VOLT, F_NN, 0, 0),
		V("R", "odpor", D_RES, F_POS, 0, 0)),
	FORMULA("Elektricka prace", "W=U*I*t", e_prace,
		V("W", "prace (energie)", D_ENERGY, F_ANY, 0, 0),
		V("U", "napeti", D_VOLT, F_ANY, 0, 0),
		V("I", "proud", D_CURR, F_ANY, 0, 0),
		VT("t")),
	FORMULA("Odpor vodice", "R=rho*l/S", e_odpor,
		V("R", "odpor", D_RES, F_POS, 0, 0),
		V("rho", "rezistivita", D_RESIST, F_POS, 0, 0),
		V("l", "delka vodice", D_LEN, F_POS, 0, 0),
		V("S", "prurez vodice", D_AREA, F_POS, U_MM2, 0)),
	FORMULA("Odpor a teplota", "R=R0*(1+alf*dt)", e_odporT,
		V("R", "odpor pri teplote t", D_RES, F_POS, 0, 0),
		V("R0", "puvodni odpor", D_RES, F_POS, 0, 0),
		V("alf", "teplotni soucinitel", D_TCOEF, F_ANY, 0, 0),
		V("dt", "zmena teploty", D_DTEMP, F_ANY, 0, 0)),
	FORMULA("Seriove zapojeni R", "R=R1+R2+R3", e_serie,
		V("R", "vysledny odpor", D_RES, F_POS, 0, 0),
		V("R1", "odpor 1", D_RES, F_NN, 0, 0),
		V("R2", "odpor 2", D_RES, F_NN, 0, 0),
		V("R3", "odpor 3 (nebo 0)", D_RES, F_NN, 0, "0")),
	FORMULA("Paralelni zapojeni R", "1/R=1/R1+1/R2", e_paral,
		V("R", "vysledny odpor", D_RES, F_POS, 0, 0),
		V("R1", "odpor 1", D_RES, F_POS, 0, 0),
		V("R2", "odpor 2", D_RES, F_POS, 0, 0)),
	FORMULA("Coulombuv zakon", "F=k*Q1*Q2/r^2", e_coulomb,
		V("F", "el. sila", D_FORCE, F_ANY, 0, 0),
		V("Q1", "naboj 1", D_CHARGE, F_ANY, 0, 0),
		V("Q2", "naboj 2", D_CHARGE, F_ANY, 0, 0),
		V("r", "vzdalenost naboju", D_LEN, F_POS, 0, 0)),
	FORMULA("Intenzita el. pole", "E=F/Q", e_intenz,
		V("E", "intenzita el. pole", D_EFIELD, F_ANY, 0, 0),
		V("F", "el. sila", D_FORCE, F_ANY, 0, 0),
		V("Q", "naboj", D_CHARGE, F_ANY, 0, 0)),
	FORMULA("Pole bodoveho naboje", "E=k*Q/r^2", e_bodove,
		V("E", "intenzita el. pole", D_EFIELD, F_ANY, 0, 0),
		V("Q", "naboj", D_CHARGE, F_ANY, 0, 0),
		V("r", "vzdalenost", D_LEN, F_POS, 0, 0)),
	FORMULA("Homogenni el. pole", "E=U/d", e_homog,
		V("E", "intenzita el. pole", D_EFIELD, F_ANY, 0, 0),
		V("U", "napeti", D_VOLT, F_ANY, 0, 0),
		V("d", "vzdalenost desek", D_LEN, F_POS, 0, 0)),
	FORMULA("Kapacita", "C=Q/U", e_kapac,
		V("C", "kapacita", D_CAP, F_POS, 0, 0),
		V("Q", "naboj", D_CHARGE, F_ANY, 0, 0),
		V("U", "napeti", D_VOLT, F_ANY, 0, 0)),
	FORMULA("Deskovy kondenzator", "C=eps0*epsr*S/d", e_desk,
		V("C", "kapacita", D_CAP, F_POS, 0, 0),
		V("epsr", "relativni permitivita", D_NONE, F_POS, 0, "1"),
		V("S", "obsah desek", D_AREA, F_POS, 0, 0),
		V("d", "vzdalenost desek", D_LEN, F_POS, 0, 0)),
	FORMULA("Energie kondenzatoru", "W=C*U^2/2", e_ekond,
		V("W", "energie", D_ENERGY, F_NN, 0, 0),
		V("C", "kapacita", D_CAP, F_POS, 0, 0),
		V("U", "napeti", D_VOLT, F_NN, 0, 0)),
	FORMULA("Kondenzatory serie", "1/C=1/C1+1/C2", e_cserie,
		V("C", "vysledna kapacita", D_CAP, F_POS, 0, 0),
		V("C1", "kapacita 1", D_CAP, F_POS, 0, 0),
		V("C2", "kapacita 2", D_CAP, F_POS, 0, 0)),
	FORMULA("Kondenzatory paralelne", "C=C1+C2", e_cparal,
		V("C", "vysledna kapacita", D_CAP, F_POS, 0, 0),
		V("C1", "kapacita 1", D_CAP, F_NN, 0, 0),
		V("C2", "kapacita 2", D_CAP, F_NN, 0, 0)),
	FORMULA("Svorkove napeti", "U=Ue-Ri*I", e_svork,
		V("U", "svorkove napeti", D_VOLT, F_ANY, 0, 0),
		V("Ue", "elektromotor. napeti", D_VOLT, F_POS, 0, 0),
		V("Ri", "vnitrni odpor", D_RES, F_NN, 0, 0),
		V("I", "proud", D_CURR, F_ANY, 0, 0)),
	FORMULA("Ohm. zakon pro obvod", "I=Ue/(R+Ri)", e_obvod,
		V("I", "proud", D_CURR, F_POS, 0, 0),
		V("Ue", "elektromotor. napeti", D_VOLT, F_POS, 0, 0),
		V("R", "vnejsi odpor", D_RES, F_NN, 0, 0),
		V("Ri", "vnitrni odpor", D_RES, F_NN, 0, 0)),
	FORMULA("Sila na vodic v mag.poli", "F=B*I*l*sin(al)", e_silavod,
		V("F", "magneticka sila", D_FORCE, F_NN, 0, 0),
		V("B", "magneticka indukce", D_BFIELD, F_POS, 0, 0),
		V("I", "proud", D_CURR, F_POS, 0, 0),
		V("l", "delka vodice v poli", D_LEN, F_POS, 0, 0),
		V("al", "uhel vodice a B", D_ANGLE, F_A90, 0, "90")),
	FORMULA("Lorentzova sila", "F=B*Q*v*sin(al)", e_lorentz,
		V("F", "magneticka sila", D_FORCE, F_NN, 0, 0),
		V("B", "magneticka indukce", D_BFIELD, F_POS, 0, 0),
		V("Q", "naboj castice", D_CHARGE, F_POS, 0, 0),
		V("v", "rychlost castice", D_VEL, F_POS, 0, 0),
		V("al", "uhel v a B", D_ANGLE, F_A90, 0, "90")),
	FORMULA("Indukce v pohyb. vodici", "Ui=B*l*v", e_indpohyb,
		V("Ui", "indukovane napeti", D_VOLT, F_NN, 0, 0),
		V("B", "magneticka indukce", D_BFIELD, F_POS, 0, 0),
		V("l", "delka vodice", D_LEN, F_POS, 0, 0),
		V("v", "rychlost vodice", D_VEL, F_NN, 0, 0)),
	FORMULA("Faradayuv zakon indukce", "Ui=N*dF/dt", e_faraday,
		V("Ui", "indukovane napeti", D_VOLT, F_ANY, 0, 0),
		V("N", "pocet zavitu", D_NONE, F_POS, 0, "1"),
		V("dF", "zmena mag. toku", D_FLUX, F_ANY, 0, 0),
		V("dt", "doba zmeny", D_TIME, F_POS, 0, 0)),
	FORMULA("Transformator", "U2/U1=N2/N1", e_transf,
		V("U2", "sekundarni napeti", D_VOLT, F_POS, 0, 0),
		V("U1", "primarni napeti", D_VOLT, F_POS, 0, 0),
		V("N2", "zavity sekundaru", D_NONE, F_POS, 0, 0),
		V("N1", "zavity primaru", D_NONE, F_POS, 0, 0)),
	FORMULA("Energie civky", "W=L*I^2/2", e_ecivky,
		V("W", "energie mag. pole", D_ENERGY, F_NN, 0, 0),
		V("L", "indukcnost", D_INDUCT, F_POS, 0, 0),
		V("I", "proud", D_CURR, F_NN, 0, 0)),
	FORMULA("Thomsonuv vzorec (LC)", "f=1/(2*pi*sqrt(L*C))", e_thomson,
		V("f", "vlastni frekvence", D_FREQ, F_POS, 0, 0),
		V("L", "indukcnost", D_INDUCT, F_POS, 0, 0),
		V("C", "kapacita", D_CAP, F_POS, 0, 0)),
	FORMULA("Induktance", "XL=2*pi*f*L", e_xl,
		V("XL", "induktance", D_RES, F_POS, 0, 0),
		V("f", "frekvence", D_FREQ, F_POS, 0, 0),
		V("L", "indukcnost", D_INDUCT, F_POS, 0, 0)),
	FORMULA("Kapacitance", "XC=1/(2*pi*f*C)", e_xc,
		V("XC", "kapacitance", D_RES, F_POS, 0, 0),
		V("f", "frekvence", D_FREQ, F_POS, 0, 0),
		V("C", "kapacita", D_CAP, F_POS, 0, 0)),
	FORMULA("Efektivni hodnota", "U=Um/sqrt(2)", e_ef,
		V("U", "efektivni hodnota", D_VOLT, F_POS, 0, 0),
		V("Um", "amplituda (max.)", D_VOLT, F_POS, 0, 0)),
	FORMULA("Faradayuv z. elektrolyzy", "m=A*I*t", e_elyza,
		V("m", "hmotnost latky", D_MASS, F_POS, 0, 0),
		V("A", "elektrochem. ekviv.", D_ECHEM, F_POS, 0, 0),
		V("I", "proud", D_CURR, F_POS, 0, 0),
		VT("t")),
};

/*=========================================================================*/
/* Termika (molekulova fyzika a termodynamika)                             */
/*=========================================================================*/

EQ(t_teplo,     A, B * C * D)
EQ(t_skup,      A, B * C)
EQ(t_kalor,     A * B * (C - G), D * E * (G - F))
EQ(t_delka,     A, B * C * D)
EQ(t_objem,     A, B * C * D)
EQ(t_stav,      A * B, C * R_GAS * D)
EQ(t_stavm,     A * B, C / D * R_GAS * E)
EQ(t_stavk,     A * B / C, D * E / F)
EQ(t_izoterm,   A * B, C * D)
EQ(t_izobar,    A / B, C / D)
EQ(t_izochor,   A / B, C / D)
EQ(t_praceplyn, A, B * C)
EQ(t_1zakon,    A, B + C)
EQ(t_carnot,    A, 1 - B / C)
EQ(t_ucin,      A, B / C)
EQ(t_latmn,     A, B / C)
EQ(t_castice,   A, B * N_A)
EQ(t_vkvadr,    A, sqrt(3 * R_GAS * B / C))
EQ(t_vnitrni,   A, 1.5 * B * R_GAS * C)
EQ(t_vedeni,    A, B * C * D * E / F)
EQ(t_vykon,     A, B / C)

static const formula_t f_termika[] = {
	FORMULA("Teplo", "Q=m*c*dt", t_teplo,
		V("Q", "teplo", D_ENERGY, F_ANY, 0, 0),
		V("m", "hmotnost", D_MASS, F_POS, 0, 0),
		V("c", "merna tep. kapacita", D_SPECHEAT, F_POS, 0, 0),
		V("dt", "zmena teploty", D_DTEMP, F_ANY, 0, 0)),
	FORMULA("Skupenske teplo", "Q=m*L", t_skup,
		V("Q", "skupenske teplo", D_ENERGY, F_POS, 0, 0),
		V("m", "hmotnost", D_MASS, F_POS, 0, 0),
		V("L", "merne skup. teplo", D_LATENT, F_POS, U_KJKG, 0)),
	FORMULA("Kalorimetricka rovnice", "m1*c1*(t1-t)=m2*c2*(t-t2)", t_kalor,
		V("m1", "hmotnost teplejsi", D_MASS, F_POS, 0, 0),
		V("c1", "mer.tep.kap. teplejsi", D_SPECHEAT, F_POS, 0, 0),
		V("t1", "teplota teplejsi", D_TEMP, F_POS, U_C, 0),
		V("m2", "hmotnost chladnejsi", D_MASS, F_POS, 0, 0),
		V("c2", "mer.tep.kap. chladn.", D_SPECHEAT, F_POS, 0, 0),
		V("t2", "teplota chladnejsi", D_TEMP, F_POS, U_C, 0),
		V("t", "vysledna teplota", D_TEMP, F_POS, U_C, 0)),
	FORMULA("Delkova roztaznost", "dl=alf*l0*dt", t_delka,
		V("dl", "prodlouzeni", D_LEN, F_ANY, 0, 0),
		V("alf", "soucinitel del. rozt.", D_TCOEF, F_POS, 0, 0),
		V("l0", "puvodni delka", D_LEN, F_POS, 0, 0),
		V("dt", "zmena teploty", D_DTEMP, F_ANY, 0, 0)),
	FORMULA("Objemova roztaznost", "dV=bet*V0*dt", t_objem,
		V("dV", "zmena objemu", D_VOL, F_ANY, 0, 0),
		V("bet", "soucinitel obj. rozt.", D_TCOEF, F_POS, 0, 0),
		V("V0", "puvodni objem", D_VOL, F_POS, 0, 0),
		V("dt", "zmena teploty", D_DTEMP, F_ANY, 0, 0)),
	FORMULA("Stavova rovnice", "p*V=n*R*T", t_stav,
		V("p", "tlak", D_PRESS, F_POS, 0, 0),
		V("V", "objem", D_VOL, F_POS, 0, 0),
		V("n", "latkove mnozstvi", D_AMOUNT, F_POS, 0, 0),
		V("T", "termodyn. teplota", D_TEMP, F_POS, 0, 0)),
	FORMULA("Stavova rovnice (m, M)", "p*V=m/M*R*T", t_stavm,
		V("p", "tlak", D_PRESS, F_POS, 0, 0),
		V("V", "objem", D_VOL, F_POS, 0, 0),
		V("m", "hmotnost plynu", D_MASS, F_POS, 0, 0),
		V("M", "molarni hmotnost", D_MOLAR, F_POS, U_GMOL, 0),
		V("T", "termodyn. teplota", D_TEMP, F_POS, 0, 0)),
	FORMULA("Stavova rce (stale m)", "p1*V1/T1=p2*V2/T2", t_stavk,
		V("p1", "tlak 1", D_PRESS, F_POS, 0, 0),
		V("V1", "objem 1", D_VOL, F_POS, 0, 0),
		V("T1", "teplota 1", D_TEMP, F_POS, 0, 0),
		V("p2", "tlak 2", D_PRESS, F_POS, 0, 0),
		V("V2", "objem 2", D_VOL, F_POS, 0, 0),
		V("T2", "teplota 2", D_TEMP, F_POS, 0, 0)),
	FORMULA("Izotermicky dej", "p1*V1=p2*V2", t_izoterm,
		V("p1", "tlak 1", D_PRESS, F_POS, 0, 0),
		V("V1", "objem 1", D_VOL, F_POS, 0, 0),
		V("p2", "tlak 2", D_PRESS, F_POS, 0, 0),
		V("V2", "objem 2", D_VOL, F_POS, 0, 0)),
	FORMULA("Izobaricky dej", "V1/T1=V2/T2", t_izobar,
		V("V1", "objem 1", D_VOL, F_POS, 0, 0),
		V("T1", "teplota 1", D_TEMP, F_POS, 0, 0),
		V("V2", "objem 2", D_VOL, F_POS, 0, 0),
		V("T2", "teplota 2", D_TEMP, F_POS, 0, 0)),
	FORMULA("Izochoricky dej", "p1/T1=p2/T2", t_izochor,
		V("p1", "tlak 1", D_PRESS, F_POS, 0, 0),
		V("T1", "teplota 1", D_TEMP, F_POS, 0, 0),
		V("p2", "tlak 2", D_PRESS, F_POS, 0, 0),
		V("T2", "teplota 2", D_TEMP, F_POS, 0, 0)),
	FORMULA("Prace plynu (izobar.)", "W=p*dV", t_praceplyn,
		V("W", "prace plynu", D_ENERGY, F_ANY, 0, 0),
		V("p", "tlak", D_PRESS, F_POS, 0, 0),
		V("dV", "zmena objemu", D_VOL, F_ANY, 0, 0)),
	FORMULA("1. termodynamicky zakon", "Q=dU+W", t_1zakon,
		V("Q", "dodane teplo", D_ENERGY, F_ANY, 0, 0),
		V("dU", "zmena vnitrni energie", D_ENERGY, F_ANY, 0, 0),
		V("W", "prace plynu", D_ENERGY, F_ANY, 0, 0)),
	FORMULA("Ucinnost Carnotova cyklu", "eta=1-T2/T1", t_carnot,
		V("eta", "max. ucinnost", D_RATIO, F_NN, 0, 0),
		V("T2", "teplota chladice", D_TEMP, F_POS, 0, 0),
		V("T1", "teplota ohrivace", D_TEMP, F_POS, 0, 0)),
	FORMULA("Ucinnost tep. stroje", "eta=W/Q1", t_ucin,
		V("eta", "ucinnost", D_RATIO, F_POS, 0, 0),
		V("W", "vykonana prace", D_ENERGY, F_POS, 0, 0),
		V("Q1", "prijate teplo", D_ENERGY, F_POS, 0, 0)),
	FORMULA("Latkove mnozstvi", "n=m/M", t_latmn,
		V("n", "latkove mnozstvi", D_AMOUNT, F_POS, 0, 0),
		V("m", "hmotnost", D_MASS, F_POS, 0, 0),
		V("M", "molarni hmotnost", D_MOLAR, F_POS, U_GMOL, 0)),
	FORMULA("Pocet castic", "N=n*NA", t_castice,
		V("N", "pocet castic", D_NONE, F_POS, 0, 0),
		V("n", "latkove mnozstvi", D_AMOUNT, F_POS, 0, 0)),
	FORMULA("Stredni kvadrat. rychl.", "vk=sqrt(3*R*T/M)", t_vkvadr,
		V("vk", "str. kvadr. rychlost", D_VEL, F_POS, 0, 0),
		V("T", "termodyn. teplota", D_TEMP, F_POS, 0, 0),
		V("M", "molarni hmotnost", D_MOLAR, F_POS, U_GMOL, 0)),
	FORMULA("Vnitrni en. (1atom.plyn)", "U=3/2*n*R*T", t_vnitrni,
		V("U", "vnitrni energie", D_ENERGY, F_POS, 0, 0),
		V("n", "latkove mnozstvi", D_AMOUNT, F_POS, 0, 0),
		V("T", "termodyn. teplota", D_TEMP, F_POS, 0, 0)),
	FORMULA("Vedeni tepla", "Q=lam*S*dt*t/d", t_vedeni,
		V("Q", "prenesene teplo", D_ENERGY, F_POS, 0, 0),
		V("lam", "soucinitel tep.vodiv.", D_THCOND, F_POS, 0, 0),
		V("S", "obsah steny", D_AREA, F_POS, 0, 0),
		V("dt", "rozdil teplot", D_DTEMP, F_POS, 0, 0),
		VT("t"),
		V("d", "tloustka steny", D_LEN, F_POS, 0, 0)),
	FORMULA("Tepelny vykon", "P=Q/t", t_vykon,
		V("P", "tepelny vykon", D_POWER, F_ANY, 0, 0),
		V("Q", "teplo", D_ENERGY, F_ANY, 0, 0),
		VT("t")),
};

/*=========================================================================*/
/* Optika (a zaklady kvantove fyziky)                                      */
/*=========================================================================*/

EQ(o_index,     A, C_L / B)
EQ(o_snell,     A * sin(B), C * sin(D))
EQ(o_mezni,     sin(A), B / C)
EQ(o_brewster,  tan(A), B / C)
EQ(o_zobraz,    1 / A + 1 / B, 1 / C)
EQ(o_mohut,     A, 1 / B)
EQ(o_zvets,     A, -B / C)
EQ(o_zvetsy,    A, B / C)
EQ(o_zrcadlo,   A, B / 2)
EQ(o_cockar,    A, (B - 1) * (1 / C + 1 / D))
EQ(o_lupa,      A, B / C)
EQ(o_dalek,     A, B / C)
EQ(o_mikro,     A, B * C / (D * E))
EQ(o_vlna,      A, B * C)
EQ(o_foton,     A, H_PL * B)
EQ(o_fotonl,    A, H_PL * C_L / B)
EQ(o_fotoef,    H_PL * A, B + C)
EQ(o_mrizka,    A * sin(B), C * D)
EQ(o_young,     A, B * C * D / E)
EQ(o_broglie,   A, H_PL / (B * C))
EQ(o_hybfot,    A, H_PL / B)

static const formula_t f_optika[] = {
	FORMULA("Index lomu", "n=c/v", o_index,
		V("n", "index lomu", D_NONE, F_POS, 0, 0),
		V("v", "rychlost svetla v lat", D_VEL, F_POS, 0, 0)),
	FORMULA("Zakon lomu (Snelluv)", "n1*sin(a1)=n2*sin(a2)", o_snell,
		V("n1", "index lomu prostr. 1", D_NONE, F_POS, 0, 0),
		V("a1", "uhel dopadu", D_ANGLE, F_A90, 0, 0),
		V("n2", "index lomu prostr. 2", D_NONE, F_POS, 0, 0),
		V("a2", "uhel lomu", D_ANGLE, F_A90, 0, 0)),
	FORMULA("Mezni uhel", "sin(am)=n2/n1", o_mezni,
		V("am", "mezni uhel", D_ANGLE, F_A90, 0, 0),
		V("n2", "index lomu (ridsi)", D_NONE, F_POS, 0, 0),
		V("n1", "index lomu (hustsi)", D_NONE, F_POS, 0, 0)),
	FORMULA("Brewsteruv uhel", "tan(aB)=n2/n1", o_brewster,
		V("aB", "Brewsteruv uhel", D_ANGLE, F_A90, 0, 0),
		V("n2", "index lomu prostr. 2", D_NONE, F_POS, 0, 0),
		V("n1", "index lomu prostr. 1", D_NONE, F_POS, 0, "1")),
	FORMULA("Zobrazovaci rovnice", "1/a+1/a'=1/f", o_zobraz,
		V("a", "vzdalenost predmetu", D_LEN, F_ANY, U_CM, 0),
		V("a'", "vzdalenost obrazu", D_LEN, F_ANY, U_CM, 0),
		V("f", "ohniskova vzdalenost", D_LEN, F_ANY, U_CM, 0)),
	FORMULA("Opticka mohutnost", "phi=1/f", o_mohut,
		V("phi", "opticka mohutnost", D_OPTPOW, F_ANY, 0, 0),
		V("f", "ohniskova vzdalenost", D_LEN, F_ANY, U_CM, 0)),
	FORMULA("Pricne zvetseni", "Z=-a'/a", o_zvets,
		V("Z", "pricne zvetseni", D_NONE, F_ANY, 0, 0),
		V("a'", "vzdalenost obrazu", D_LEN, F_ANY, U_CM, 0),
		V("a", "vzdalenost predmetu", D_LEN, F_ANY, U_CM, 0)),
	FORMULA("Zvetseni z velikosti", "Z=y'/y", o_zvetsy,
		V("Z", "pricne zvetseni", D_NONE, F_ANY, 0, 0),
		V("y'", "velikost obrazu", D_LEN, F_ANY, U_CM, 0),
		V("y", "velikost predmetu", D_LEN, F_ANY, U_CM, 0)),
	FORMULA("Kulove zrcadlo", "f=r/2", o_zrcadlo,
		V("f", "ohniskova vzdalenost", D_LEN, F_ANY, U_CM, 0),
		V("r", "polomer krivosti", D_LEN, F_ANY, U_CM, 0)),
	FORMULA("Tenka cocka (vzduch)", "phi=(n-1)*(1/r1+1/r2)", o_cockar,
		V("phi", "opticka mohutnost", D_OPTPOW, F_ANY, 0, 0),
		V("n", "index lomu cocky", D_NONE, F_POS, 0, 0),
		V("r1", "polomer plochy 1", D_LEN, F_ANY, U_CM, 0),
		V("r2", "polomer plochy 2", D_LEN, F_ANY, U_CM, 0)),
	FORMULA("Lupa", "Z=d/f", o_lupa,
		V("Z", "uhlove zvetseni", D_NONE, F_POS, 0, 0),
		V("d", "konvencni zrak. vzd.", D_LEN, F_POS, U_CM, "25"),
		V("f", "ohniskova vzdalenost", D_LEN, F_POS, U_CM, 0)),
	FORMULA("Dalekohled", "Z=f1/f2", o_dalek,
		V("Z", "uhlove zvetseni", D_NONE, F_POS, 0, 0),
		V("f1", "ohnisko objektivu", D_LEN, F_POS, U_CM, 0),
		V("f2", "ohnisko okularu", D_LEN, F_POS, U_CM, 0)),
	FORMULA("Mikroskop", "Z=D*d/(f1*f2)", o_mikro,
		V("Z", "uhlove zvetseni", D_NONE, F_POS, 0, 0),
		V("D", "opticky interval", D_LEN, F_POS, U_CM, 0),
		V("d", "konvencni zrak. vzd.", D_LEN, F_POS, U_CM, "25"),
		V("f1", "ohnisko objektivu", D_LEN, F_POS, U_CM, 0),
		V("f2", "ohnisko okularu", D_LEN, F_POS, U_CM, 0)),
	FORMULA("Vlneni (vlnova delka)", "v=lam*f", o_vlna,
		V("v", "rychlost vlneni", D_VEL, F_POS, 0, 0),
		V("lam", "vlnova delka", D_LEN, F_POS, 0, 0),
		V("f", "frekvence", D_FREQ, F_POS, 0, 0)),
	FORMULA("Energie fotonu", "E=h*f", o_foton,
		V("E", "energie fotonu", D_ENERGY, F_POS, U_EV, 0),
		V("f", "frekvence", D_FREQ, F_POS, 0, 0)),
	FORMULA("Energie fotonu (lam)", "E=h*c/lam", o_fotonl,
		V("E", "energie fotonu", D_ENERGY, F_POS, U_EV, 0),
		V("lam", "vlnova delka", D_LEN, F_POS, U_NM, 0)),
	FORMULA("Fotoelektricky jev", "h*f=Wv+Ek", o_fotoef,
		V("f", "frekvence zareni", D_FREQ, F_POS, 0, 0),
		V("Wv", "vystupni prace", D_ENERGY, F_POS, U_EV, 0),
		V("Ek", "max. kinet. energie", D_ENERGY, F_NN, U_EV, 0)),
	FORMULA("Opticka mrizka", "b*sin(al)=k*lam", o_mrizka,
		V("b", "mrizkova konstanta", D_LEN, F_POS, U_UM, 0),
		V("al", "uhel maxima", D_ANGLE, F_A90, 0, 0),
		V("k", "rad maxima", D_NONE, F_NN, 0, 0),
		V("lam", "vlnova delka", D_LEN, F_POS, U_NM, 0)),
	FORMULA("Dvojstrbina (Young)", "y=k*lam*l/d", o_young,
		V("y", "vzdal. max. od stredu", D_LEN, F_NN, 0, 0),
		V("k", "rad maxima", D_NONE, F_NN, 0, 0),
		V("lam", "vlnova delka", D_LEN, F_POS, U_NM, 0),
		V("l", "vzdalenost stinitka", D_LEN, F_POS, 0, 0),
		V("d", "vzdalenost strbin", D_LEN, F_POS, 0, 0)),
	FORMULA("de Broglieho vln. delka", "lam=h/(m*v)", o_broglie,
		V("lam", "vlnova delka", D_LEN, F_POS, U_NM, 0),
		V("m", "hmotnost castice", D_MASS, F_POS, 0, 0),
		V("v", "rychlost castice", D_VEL, F_POS, 0, 0)),
	FORMULA("Hybnost fotonu", "p=h/lam", o_hybfot,
		V("p", "hybnost fotonu", D_MOMENTUM, F_POS, 0, 0),
		V("lam", "vlnova delka", D_LEN, F_POS, U_NM, 0)),
};

/*=========================================================================*/

const category_t categories[] = {
	{ "Kinematika", f_kinematika, N(f_kinematika) },
	{ "Dynamika", f_dynamika, N(f_dynamika) },
	{ "Elektrina a magnet.", f_elektrina, N(f_elektrina) },
	{ "Termika", f_termika, N(f_termika) },
	{ "Optika", f_optika, N(f_optika) },
};
const int category_count = N(categories);

const constant_t constants[] = {
	{ "g",    "tihove zrychleni",    9.80665,          "m/s2" },
	{ "c",    "rychlost svetla",     C_L,              "m/s" },
	{ "kap",  "gravitacni konst.",   KAPPA,            "N*m2/kg2" },
	{ "h",    "Planckova konstanta", H_PL,             "J*s" },
	{ "e",    "elementarni naboj",   1.602176634e-19,  "C" },
	{ "me",   "hmotnost elektronu",  9.1093837015e-31, "kg" },
	{ "mp",   "hmotnost protonu",    1.67262192369e-27,"kg" },
	{ "u",    "atom. hmot. jedn.",   1.66053906660e-27,"kg" },
	{ "NA",   "Avogadrova konst.",   N_A,              "1/mol" },
	{ "k",    "Boltzmannova konst.", 1.380649e-23,     "J/K" },
	{ "R",    "molarni plyn. konst.",R_GAS,            "J/(K*mol)" },
	{ "Vm",   "molar.objem (0C,1atm)",22.41396954e-3,  "m3/mol" },
	{ "eps0", "permitivita vakua",   EPS0,             "F/m" },
	{ "mu0",  "permeabilita vakua",  1.25663706212e-6, "H/m" },
	{ "k",    "Coulombova konst.",   K_E,              "N*m2/C2" },
	{ "sig",  "Stefan-Boltzmann",    5.670374419e-8,   "W/(m2K4)" },
	{ "Mz",   "hmotnost Zeme",       5.972e24,         "kg" },
	{ "Rz",   "polomer Zeme",        6.378e6,          "m" },
	{ "Ms",   "hmotnost Slunce",     1.989e30,         "kg" },
	{ "AU",   "astronom. jednotka",  1.495978707e11,   "m" },
	{ "p0",   "normalni tlak",       101325,           "Pa" },
	{ "T0",   "0 C v kelvinech",     273.15,           "K" },
};
const int constant_count = N(constants);
