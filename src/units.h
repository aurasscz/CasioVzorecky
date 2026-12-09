#ifndef UNITS_H
#define UNITS_H

/* Fyzikalni rozmery (druhy velicin). Kazda velicina ve vzorci ma jeden
   rozmer; ten urcuje, mezi kterymi jednotkami lze prepinat. */
enum {
	D_NONE,     /* bezrozmerna (index lomu, soucinitel treni, ...) */
	D_RATIO,    /* pomer: - nebo % (ucinnost) */
	D_LEN,
	D_TIME,
	D_VEL,
	D_ACC,
	D_MASS,
	D_FORCE,
	D_ENERGY,
	D_POWER,
	D_PRESS,
	D_TEMP,     /* absolutni teplota (K, C, F) */
	D_DTEMP,    /* rozdil teplot */
	D_ANGLE,
	D_FREQ,
	D_ANGVEL,
	D_AREA,
	D_VOL,
	D_DENS,
	D_MOMENTUM,
	D_TORQUE,
	D_SPRING,
	D_CHARGE,
	D_VOLT,
	D_CURR,
	D_RES,
	D_CAP,
	D_EFIELD,
	D_RESIST,   /* rezistivita */
	D_TCOEF,    /* teplotni soucinitel 1/K */
	D_SPECHEAT, /* merna tepelna kapacita */
	D_LATENT,   /* merne skupenske teplo */
	D_AMOUNT,
	D_MOLAR,
	D_BFIELD,
	D_INDUCT,
	D_FLUX,
	D_OPTPOW,
	D_THCOND,
	D_ECHEM,    /* elektrochemicky ekvivalent */
	D_COUNT
};

typedef struct {
	const char *name;
	double factor;  /* SI = hodnota * factor + offset */
	double offset;
} unit_t;

typedef struct {
	const char *name;      /* nazev rozmeru (pro prevodnik jednotek) */
	const unit_t *units;
	int count;
} dim_t;

extern const dim_t dims[D_COUNT];

/* Prevod hodnoty v jednotce [u] rozmeru [d] na SI a zpet */
double unit_to_si(int d, int u, double x);
double unit_from_si(int d, int u, double si);

#endif
