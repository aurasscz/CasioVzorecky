#include "units.h"

#define N(a) (int)(sizeof(a) / sizeof((a)[0]))
#define PI 3.14159265358979323846

static const unit_t u_none[] = { {"", 1, 0} };
static const unit_t u_ratio[] = { {"%", 0.01, 0}, {"-", 1, 0} };
static const unit_t u_len[] = {
	{"m", 1, 0}, {"km", 1e3, 0}, {"dm", 1e-1, 0}, {"cm", 1e-2, 0},
	{"mm", 1e-3, 0}, {"um", 1e-6, 0}, {"nm", 1e-9, 0},
};
static const unit_t u_time[] = {
	{"s", 1, 0}, {"ms", 1e-3, 0}, {"us", 1e-6, 0}, {"min", 60, 0},
	{"h", 3600, 0}, {"den", 86400, 0},
};
static const unit_t u_vel[] = {
	{"m/s", 1, 0}, {"km/h", 1 / 3.6, 0}, {"km/s", 1e3, 0}, {"cm/s", 1e-2, 0},
};
static const unit_t u_acc[] = { {"m/s2", 1, 0}, {"cm/s2", 1e-2, 0} };
static const unit_t u_mass[] = {
	{"kg", 1, 0}, {"g", 1e-3, 0}, {"mg", 1e-6, 0}, {"t", 1e3, 0},
	{"u", 1.66053906660e-27, 0},
};
static const unit_t u_force[] = {
	{"N", 1, 0}, {"kN", 1e3, 0}, {"MN", 1e6, 0}, {"mN", 1e-3, 0},
};
static const unit_t u_energy[] = {
	{"J", 1, 0}, {"kJ", 1e3, 0}, {"MJ", 1e6, 0}, {"GJ", 1e9, 0},
	{"mJ", 1e-3, 0}, {"Wh", 3600, 0}, {"kWh", 3.6e6, 0},
	{"eV", 1.602176634e-19, 0}, {"keV", 1.602176634e-16, 0},
	{"MeV", 1.602176634e-13, 0}, {"cal", 4.1868, 0}, {"kcal", 4186.8, 0},
};
static const unit_t u_power[] = {
	{"W", 1, 0}, {"kW", 1e3, 0}, {"MW", 1e6, 0}, {"GW", 1e9, 0},
	{"mW", 1e-3, 0},
};
static const unit_t u_press[] = {
	{"Pa", 1, 0}, {"hPa", 1e2, 0}, {"kPa", 1e3, 0}, {"MPa", 1e6, 0},
	{"bar", 1e5, 0}, {"atm", 101325, 0}, {"torr", 101325.0 / 760, 0},
};
static const unit_t u_temp[] = {
	{"K", 1, 0}, {"C", 1, 273.15}, {"F", 5.0 / 9, 459.67 * 5 / 9},
};
static const unit_t u_dtemp[] = { {"K", 1, 0}, {"C", 1, 0}, {"F", 5.0 / 9, 0} };
static const unit_t u_angle[] = { {"deg", PI / 180, 0}, {"rad", 1, 0} };
static const unit_t u_freq[] = {
	{"Hz", 1, 0}, {"kHz", 1e3, 0}, {"MHz", 1e6, 0}, {"GHz", 1e9, 0},
	{"1/min", 1.0 / 60, 0},
};
static const unit_t u_angvel[] = {
	{"rad/s", 1, 0}, {"deg/s", PI / 180, 0}, {"ot/s", 2 * PI, 0},
	{"ot/min", 2 * PI / 60, 0},
};
static const unit_t u_area[] = {
	{"m2", 1, 0}, {"dm2", 1e-2, 0}, {"cm2", 1e-4, 0}, {"mm2", 1e-6, 0},
	{"km2", 1e6, 0}, {"ha", 1e4, 0},
};
static const unit_t u_vol[] = {
	{"m3", 1, 0}, {"dm3", 1e-3, 0}, {"l", 1e-3, 0}, {"cm3", 1e-6, 0},
	{"ml", 1e-6, 0}, {"mm3", 1e-9, 0},
};
static const unit_t u_dens[] = {
	{"kg/m3", 1, 0}, {"g/cm3", 1e3, 0}, {"kg/l", 1e3, 0},
};
static const unit_t u_momentum[] = { {"kg*m/s", 1, 0}, {"N*s", 1, 0} };
static const unit_t u_torque[] = { {"N*m", 1, 0}, {"kN*m", 1e3, 0} };
static const unit_t u_spring[] = { {"N/m", 1, 0}, {"N/cm", 1e2, 0}, {"kN/m", 1e3, 0} };
static const unit_t u_charge[] = {
	{"C", 1, 0}, {"mC", 1e-3, 0}, {"uC", 1e-6, 0}, {"nC", 1e-9, 0},
	{"pC", 1e-12, 0}, {"e", 1.602176634e-19, 0}, {"A*h", 3600, 0},
	{"mA*h", 3.6, 0},
};
static const unit_t u_volt[] = {
	{"V", 1, 0}, {"mV", 1e-3, 0}, {"uV", 1e-6, 0}, {"kV", 1e3, 0},
	{"MV", 1e6, 0},
};
static const unit_t u_curr[] = {
	{"A", 1, 0}, {"mA", 1e-3, 0}, {"uA", 1e-6, 0}, {"kA", 1e3, 0},
};
static const unit_t u_res[] = {
	{"Ohm", 1, 0}, {"kOhm", 1e3, 0}, {"MOhm", 1e6, 0}, {"mOhm", 1e-3, 0},
};
static const unit_t u_cap[] = {
	{"F", 1, 0}, {"mF", 1e-3, 0}, {"uF", 1e-6, 0}, {"nF", 1e-9, 0},
	{"pF", 1e-12, 0},
};
static const unit_t u_efield[] = { {"V/m", 1, 0}, {"kV/m", 1e3, 0}, {"N/C", 1, 0} };
static const unit_t u_resist[] = {
	{"Ohm*m", 1, 0}, {"uOhm*m", 1e-6, 0}, {"nOhm*m", 1e-9, 0},
};
static const unit_t u_tcoef[] = { {"1/K", 1, 0} };
static const unit_t u_specheat[] = { {"J/kgK", 1, 0}, {"kJ/kgK", 1e3, 0} };
static const unit_t u_latent[] = { {"J/kg", 1, 0}, {"kJ/kg", 1e3, 0}, {"MJ/kg", 1e6, 0} };
static const unit_t u_amount[] = { {"mol", 1, 0}, {"mmol", 1e-3, 0}, {"kmol", 1e3, 0} };
static const unit_t u_molar[] = { {"kg/mol", 1, 0}, {"g/mol", 1e-3, 0} };
static const unit_t u_bfield[] = {
	{"T", 1, 0}, {"mT", 1e-3, 0}, {"uT", 1e-6, 0}, {"nT", 1e-9, 0},
};
static const unit_t u_induct[] = { {"H", 1, 0}, {"mH", 1e-3, 0}, {"uH", 1e-6, 0} };
static const unit_t u_flux[] = { {"Wb", 1, 0}, {"mWb", 1e-3, 0} };
static const unit_t u_optpow[] = { {"D", 1, 0} };
static const unit_t u_thcond[] = { {"W/mK", 1, 0} };
static const unit_t u_echem[] = { {"kg/C", 1, 0}, {"mg/C", 1e-6, 0} };

#define DIM(name, u) { name, u, N(u) }

const dim_t dims[D_COUNT] = {
	[D_NONE]     = DIM("Bezrozmerne", u_none),
	[D_RATIO]    = DIM("Pomer", u_ratio),
	[D_LEN]      = DIM("Delka", u_len),
	[D_TIME]     = DIM("Cas", u_time),
	[D_VEL]      = DIM("Rychlost", u_vel),
	[D_ACC]      = DIM("Zrychleni", u_acc),
	[D_MASS]     = DIM("Hmotnost", u_mass),
	[D_FORCE]    = DIM("Sila", u_force),
	[D_ENERGY]   = DIM("Energie, prace", u_energy),
	[D_POWER]    = DIM("Vykon", u_power),
	[D_PRESS]    = DIM("Tlak", u_press),
	[D_TEMP]     = DIM("Teplota", u_temp),
	[D_DTEMP]    = DIM("Rozdil teplot", u_dtemp),
	[D_ANGLE]    = DIM("Uhel", u_angle),
	[D_FREQ]     = DIM("Frekvence", u_freq),
	[D_ANGVEL]   = DIM("Uhlova rychlost", u_angvel),
	[D_AREA]     = DIM("Obsah", u_area),
	[D_VOL]      = DIM("Objem", u_vol),
	[D_DENS]     = DIM("Hustota", u_dens),
	[D_MOMENTUM] = DIM("Hybnost", u_momentum),
	[D_TORQUE]   = DIM("Moment sily", u_torque),
	[D_SPRING]   = DIM("Tuhost", u_spring),
	[D_CHARGE]   = DIM("Naboj", u_charge),
	[D_VOLT]     = DIM("Napeti", u_volt),
	[D_CURR]     = DIM("Proud", u_curr),
	[D_RES]      = DIM("Odpor", u_res),
	[D_CAP]      = DIM("Kapacita", u_cap),
	[D_EFIELD]   = DIM("Intenzita el. pole", u_efield),
	[D_RESIST]   = DIM("Rezistivita", u_resist),
	[D_TCOEF]    = DIM("Teplotni soucinitel", u_tcoef),
	[D_SPECHEAT] = DIM("Merna tep. kapacita", u_specheat),
	[D_LATENT]   = DIM("Merne skup. teplo", u_latent),
	[D_AMOUNT]   = DIM("Latkove mnozstvi", u_amount),
	[D_MOLAR]    = DIM("Molarni hmotnost", u_molar),
	[D_BFIELD]   = DIM("Magneticka indukce", u_bfield),
	[D_INDUCT]   = DIM("Indukcnost", u_induct),
	[D_FLUX]     = DIM("Magneticky tok", u_flux),
	[D_OPTPOW]   = DIM("Opticka mohutnost", u_optpow),
	[D_THCOND]   = DIM("Tepelna vodivost", u_thcond),
	[D_ECHEM]    = DIM("Elektrochem. ekv.", u_echem),
};

double unit_to_si(int d, int u, double x)
{
	const unit_t *un = &dims[d].units[u];
	return x * un->factor + un->offset;
}

double unit_from_si(int d, int u, double si)
{
	const unit_t *un = &dims[d].units[u];
	return (si - un->offset) / un->factor;
}
