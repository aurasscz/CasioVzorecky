/* Resic vzorcu - add-in pro Casio fx-9860GIII (gint)

   Obrazovka 128x64, font 5x7 -> 21 znaku x 8 radku (radek = 8 px). */

#include <gint/display.h>
#include <gint/keyboard.h>
#include <gint/gint.h>
#include <string.h>
#include <math.h>

#include "formulas.h"
#include "units.h"
#include "solver.h"
#include "numfmt.h"

#define COLS     21
#define CW       6      /* sirka znaku vcetne mezery */
#define RH       8      /* vyska radku */
#define IN_LEN   40     /* max. delka vstupu */

/*---------------------------------------------------------------------------
  Pomocne kresleni
---------------------------------------------------------------------------*/

static void text(int col, int row, int fg, const char *s)
{
	dtext(1 + col * CW, row * RH, fg, s);
}

/* Text zarovnany doprava (konci na poslednim sloupci) */
static void text_right(int row, int fg, const char *s)
{
	dtext(128 - (int)strlen(s) * CW, row * RH, fg, s);
}

static void bar(int row, const char *s)
{
	drect(0, row * RH, 127, row * RH + RH - 1, C_BLACK);
	text(0, row, C_WHITE, s);
}

static void highlight(int row)
{
	drect(0, row * RH, 127, row * RH + RH - 1, C_BLACK);
}

/* Spodni radek oddeleny carou */
static void footer(const char *s)
{
	dhline(56, C_BLACK);
	dtext(1, 57, C_BLACK, s);
}

/* Zkopiruje nejvyse n znaku */
static void copy_n(char *dst, const char *src, int n)
{
	int len = strlen(src);
	if(len > n) len = n;
	memcpy(dst, src, len);
	dst[len] = 0;
}

/* Okno se zpravou; ceka na klavesu */
static void message(const char *l1, const char *l2, const char *l3)
{
	drect_border(4, 12, 123, 51, C_WHITE, 1, C_BLACK);
	drect_border(6, 14, 121, 49, C_NONE, 1, C_BLACK);
	int y = 17;
	const char *lines[3] = { l1, l2, l3 };
	for(int i = 0; i < 3; i++) {
		if(!lines[i]) continue;
		char buf[20];
		copy_n(buf, lines[i], 19);
		int w = strlen(buf) * CW;
		dtext(64 - w / 2, y, C_BLACK, buf);
		y += 10;
	}
	dupdate();
	getkey();
}

/*---------------------------------------------------------------------------
  Obecny seznam s posuvem
---------------------------------------------------------------------------*/

typedef void (*item_fn)(int i, char *buf, void *ctx);

/* Zobrazi seznam a vrati vybranou polozku, nebo -1 pri EXIT.
   [foot] (muze byt NULL) vraci text spodniho radku pro vybranou polozku.
   [digits]: klavesy 1-9 vybiraji polozku primo. */
static int list_menu(const char *title, int count, item_fn item,
	item_fn foot, void *ctx, int *sel, int digits)
{
	int rows = foot ? 6 : 7;
	int top = 0;
	char buf[64];

	while(1) {
		if(*sel < 0) *sel = 0;
		if(*sel >= count) *sel = count - 1;
		if(*sel < top) top = *sel;
		if(*sel >= top + rows) top = *sel - rows + 1;

		dclear(C_WHITE);
		bar(0, title);
		/* indikator pozice */
		if(count > rows) {
			char pos[12];
			int p = 0, n = *sel + 1;
			char tmp[6]; int t = 0;
			do { tmp[t++] = '0' + n % 10; n /= 10; } while(n);
			while(t) pos[p++] = tmp[--t];
			pos[p++] = '/';
			n = count;
			do { tmp[t++] = '0' + n % 10; n /= 10; } while(n);
			while(t) pos[p++] = tmp[--t];
			pos[p] = 0;
			drect(127 - p * CW - 1, 0, 127, RH - 1, C_BLACK);
			text_right(0, C_WHITE, pos);
		}

		for(int r = 0; r < rows && top + r < count; r++) {
			int i = top + r;
			item(i, buf, ctx);
			char line[COLS + 1];
			copy_n(line, buf, COLS);
			if((int)strlen(buf) > COLS) line[COLS - 1] = '>';
			int fg = C_BLACK;
			if(i == *sel) { highlight(r + 1); fg = C_WHITE; }
			text(0, r + 1, fg, line);
		}
		if(foot) {
			foot(*sel, buf, ctx);
			char line[COLS + 1];
			copy_n(line, buf, COLS);
			footer(line);
		}
		dupdate();

		key_event_t ev = getkey();
		int k = ev.key;
		if(k == KEY_UP) *sel = (*sel == 0) ? count - 1 : *sel - 1;
		else if(k == KEY_DOWN) *sel = (*sel == count - 1) ? 0 : *sel + 1;
		else if(k == KEY_EXE || k == KEY_RIGHT) return *sel;
		else if(k == KEY_EXIT || k == KEY_LEFT) return -1;
		else if(digits) {
			static const int dk[] = { KEY_1, KEY_2, KEY_3, KEY_4, KEY_5,
				KEY_6, KEY_7, KEY_8, KEY_9 };
			for(int d = 0; d < 9 && d < count; d++)
				if(k == dk[d]) { *sel = d; return d; }
		}
	}
}

/*---------------------------------------------------------------------------
  Editace vstupu
---------------------------------------------------------------------------*/

/* Prevede stisk klavesy na text pro vstup (NULL = neni editacni klavesa) */
static const char *key_text(key_event_t ev)
{
	if(ev.shift) {
		if(ev.key == KEY_EXP) return "pi";
		if(ev.key == KEY_SQUARE) return "sqrt(";
		return NULL;
	}
	switch(ev.key) {
	case KEY_0: return "0";
	case KEY_1: return "1";
	case KEY_2: return "2";
	case KEY_3: return "3";
	case KEY_4: return "4";
	case KEY_5: return "5";
	case KEY_6: return "6";
	case KEY_7: return "7";
	case KEY_8: return "8";
	case KEY_9: return "9";
	case KEY_DOT: return ".";
	case KEY_EXP: return "E";
	case KEY_NEG: return "-";
	case KEY_ADD: return "+";
	case KEY_SUB: return "-";
	case KEY_MUL: return "*";
	case KEY_DIV: return "/";
	case KEY_POWER: return "^";
	case KEY_SQUARE: return "^2";
	case KEY_LEFTP: return "(";
	case KEY_RIGHTP: return ")";
	}
	return NULL;
}

static void input_append(char *in, const char *s)
{
	if(strlen(in) + strlen(s) < IN_LEN) strcat(in, s);
}

static void input_backspace(char *in)
{
	int n = strlen(in);
	if(n >= 5 && !strcmp(in + n - 5, "sqrt(")) in[n - 5] = 0;
	else if(n >= 2 && !strcmp(in + n - 2, "pi")) in[n - 2] = 0;
	else if(n > 0) in[n - 1] = 0;
}

/* Text vstupu pro zobrazeni v poli sirky [w] */
static void input_view(const char *in, int editing, int w, char *out)
{
	char tmp[IN_LEN + 2];
	strcpy(tmp, in);
	if(editing) strcat(tmp, "_");
	int n = strlen(tmp);
	if(n <= w) { strcpy(out, tmp); return; }

	if(editing) {
		/* konec vstupu je dulezitejsi */
		out[0] = '<';
		strcpy(out + 1, tmp + n - (w - 1));
		return;
	}
	/* dlouhy vyraz: zobrazime jeho hodnotu */
	double x;
	if(!eval_expr(in, &x)) {
		fmt_num(x, 10, w, out);
		return;
	}
	copy_n(out, tmp, w - 1);
	strcat(out, ">");
}

/*---------------------------------------------------------------------------
  Stav otevreneho vzorce
---------------------------------------------------------------------------*/

static struct {
	const formula_t *f;
	char in[MAXV][IN_LEN];
	unsigned char unit[MAXV];
	int result_var;     /* -1 = zadny vysledek */
	double result;      /* v SI */
} st;

static void state_reset_values(void)
{
	for(int i = 0; i < st.f->nvars; i++) {
		const var_t *v = &st.f->vars[i];
		st.in[i][0] = 0;
		if(v->def) strcpy(st.in[i], v->def);
	}
	st.result_var = -1;
}

static void state_open(const formula_t *f)
{
	if(st.f == f) return;   /* stejny vzorec: hodnoty zustanou */
	st.f = f;
	for(int i = 0; i < f->nvars; i++) st.unit[i] = f->vars[i].unit;
	state_reset_values();
}

static void unit_cycle(int i, int dir)
{
	int n = dims[st.f->vars[i].dim].count;
	st.unit[i] = (st.unit[i] + dir + n) % n;
}

static const char *unit_name(int i)
{
	return dims[st.f->vars[i].dim].units[st.unit[i]].name;
}

/*---------------------------------------------------------------------------
  Obrazovka vysledku
---------------------------------------------------------------------------*/

static void show_result(const solution_t *s, int var)
{
	const var_t *v = &st.f->vars[var];
	int sel = 0;

	while(1) {
		dclear(C_WHITE);
		char title[40];
		strcpy(title, "Vysledek: ");
		strcat(title, v->sym);
		bar(0, title);
		text(0, 1, C_BLACK, v->desc);

		const char *un = unit_name(var);
		int ulen = strlen(un);
		int row = 2;
		for(int i = 0; i < s->count; i++, row++) {
			char buf[48], num[24];
			strcpy(buf, v->sym);
			if(s->count > 1) {
				int n = strlen(buf);
				buf[n] = '1' + i;
				buf[n + 1] = 0;
			}
			strcat(buf, "=");
			int avail = COLS - strlen(buf) - (ulen ? ulen + 1 : 0);
			double x = unit_from_si(v->dim, st.unit[var], s->roots[i]);
			fmt_num(x, 10, avail, num);
			strcat(buf, num);
			int fg = C_BLACK;
			if(s->count > 1 && i == sel) { highlight(row); fg = C_WHITE; }
			text(0, row, fg, buf);
			if(ulen) text_right(row, fg, un);
		}
		if(s->outside)
			text(0, row++, C_BLACK, "Pozor: mimo obvykly");
		if(s->outside)
			text(0, row++, C_BLACK, "obor (zaporne)!");

		footer(s->count > 1 ? "<>:jedn. ^v:vyber EXE"
		                    : "<>:jednotka  EXE:OK");
		dupdate();

		key_event_t ev = getkey();
		if(ev.key == KEY_LEFT) unit_cycle(var, -1);
		else if(ev.key == KEY_RIGHT) unit_cycle(var, +1);
		else if(ev.key == KEY_UP && sel > 0) sel--;
		else if(ev.key == KEY_DOWN && sel < s->count - 1) sel++;
		else if(ev.key == KEY_EXE || ev.key == KEY_EXIT) break;
	}
	st.result_var = var;
	st.result = s->roots[sel];
}

/*---------------------------------------------------------------------------
  Vypocet
---------------------------------------------------------------------------*/

static void compute(void)
{
	const formula_t *f = st.f;
	int unknown = -1, missing = 0;
	double v[MAXV];

	for(int i = 0; i < f->nvars; i++) {
		if(!st.in[i][0]) {
			missing++;
			unknown = i;
			continue;
		}
		double x;
		if(eval_expr(st.in[i], &x)) {
			char l2[COLS + 1];
			strcpy(l2, "u veliciny ");
			strcat(l2, f->vars[i].sym);
			message("Chyba v zadani", l2, NULL);
			return;
		}
		v[i] = unit_to_si(f->vars[i].dim, st.unit[i], x);
	}

	if(missing == 0) {
		message("Vse je zadano.", "Hledanou velicinu", "smaz klavesou AC.");
		return;
	}
	if(missing > 1) {
		message("Nech prazdnou jen", "jednu velicinu", "(tu hledanou).");
		return;
	}
	v[unknown] = 0;

	dclear(C_WHITE);
	bar(0, "Pocitam...");
	dupdate();

	solution_t s;
	solve(f, unknown, v, &s);

	if(s.count == -1) {
		message("Velicinu nelze", "urcit: rovnice plati", "pro kazdou hodnotu.");
		return;
	}
	if(s.count == 0) {
		message("Reseni neexistuje.", "Zkontroluj zadane", "hodnoty a jednotky.");
		st.result_var = -1;
		return;
	}
	show_result(&s, unknown);
}

/*---------------------------------------------------------------------------
  Obrazovka vzorce
---------------------------------------------------------------------------*/

static void formula_screen(const formula_t *f)
{
	state_open(f);
	int sel = 0, top = 0;
	int editing = 0;
	char backup[IN_LEN];

	/* zacneme na prvni prazdne velicine */
	for(int i = 0; i < f->nvars; i++)
		if(!st.in[i][0] && st.result_var != i) { sel = i; break; }

	/* dlouhy vzorec se zalomi za "=", pokud to jde */
	int exprlen = strlen(f->expr);
	int head = (exprlen > COLS) ? 2 : 1;
	int split = COLS;
	const char *eq = strchr(f->expr, '=');
	if(head == 2 && eq) {
		int p = eq - f->expr + 1;
		if(p <= COLS && exprlen - p <= COLS) split = p;
	}
	int rows = 7 - head;

	while(1) {
		if(sel < top) top = sel;
		if(sel >= top + rows) top = sel - rows + 1;

		dclear(C_WHITE);
		/* vzorec nahore, pripadne na dva radky */
		drect(0, 0, 127, head * RH - 1, C_BLACK);
		char line[COLS + 1];
		copy_n(line, f->expr, split);
		text(0, 0, C_WHITE, line);
		if(head == 2) {
			copy_n(line, f->expr + split, COLS);
			text_right(1, C_WHITE, line);
		}

		for(int r = 0; r < rows && top + r < f->nvars; r++) {
			int i = top + r, row = head + r;
			const var_t *v = &f->vars[i];
			int fg = C_BLACK;
			if(i == sel) { highlight(row); fg = C_WHITE; }

			char sym[8];
			copy_n(sym, v->sym, 4);
			text(0, row, fg, sym);
			text(4, row, fg, "=");

			const char *un = unit_name(i);
			int ulen = strlen(un);
			if(ulen) text_right(row, fg, un);
			int avail = COLS - 5 - (ulen ? ulen + 1 : 0);

			char val[COLS + 2];
			if(i == sel && editing) input_view(st.in[i], 1, avail, val);
			else if(st.in[i][0]) input_view(st.in[i], 0, avail, val);
			else if(st.result_var == i) {
				double x = unit_from_si(v->dim, st.unit[i], st.result);
				fmt_num(x, 10, avail, val);
			}
			else strcpy(val, "?");
			text(5, row, fg, val);
		}

		/* spodni radek: popis vybrane veliciny */
		if(editing) footer("EXE:ok EXIT:zrusit");
		else if(st.result_var == sel && !st.in[sel][0])
			footer("vysledek (EXE=znovu)");
		else footer(f->vars[sel].desc);
		dupdate();

		key_event_t ev = getkey();
		int k = ev.key;
		const char *t = key_text(ev);

		if(t) {
			if(!editing) {
				strcpy(backup, st.in[sel]);
				st.in[sel][0] = 0;
				editing = 1;
			}
			input_append(st.in[sel], t);
			continue;
		}

		if(k == KEY_DEL) {
			if(!editing) {
				strcpy(backup, st.in[sel]);
				editing = 1;
			}
			input_backspace(st.in[sel]);
			continue;
		}

		/* ukonceni editace pri jakekoli jine klavese */
		if(editing) {
			if(k == KEY_EXIT) {
				strcpy(st.in[sel], backup);
				editing = 0;
				continue;
			}
			if(k == KEY_ACON) {
				/* AC behem psani: vstup smazat, velicina bude hledana */
				st.in[sel][0] = 0;
				editing = 0;
				st.result_var = -1;
				continue;
			}
			double x;
			if(st.in[sel][0] && eval_expr(st.in[sel], &x)) {
				message("Chyba ve vyrazu", st.in[sel], "Oprav ho (DEL).");
				continue;
			}
			editing = 0;
			if(strcmp(backup, st.in[sel])) st.result_var = -1;
			if(k == KEY_EXE) {
				if(sel < f->nvars - 1) sel++;
				continue;
			}
		}

		if(k == KEY_UP) sel = (sel == 0) ? f->nvars - 1 : sel - 1;
		else if(k == KEY_DOWN) sel = (sel == f->nvars - 1) ? 0 : sel + 1;
		else if(k == KEY_LEFT || k == KEY_RIGHT) {
			unit_cycle(sel, k == KEY_LEFT ? -1 : +1);
			/* zmena jednotky zadane hodnoty meni zadani */
			if(st.in[sel][0]) st.result_var = -1;
		}
		else if(k == KEY_ACON || k == KEY_F1) {
			if(st.in[sel][0]) st.result_var = -1;
			st.in[sel][0] = 0;
		}
		else if(k == KEY_F2) state_reset_values();
		else if(k == KEY_EXE || k == KEY_F6) compute();
		else if(k == KEY_EXIT) return;
	}
}

/*---------------------------------------------------------------------------
  Seznamy vzorcu
---------------------------------------------------------------------------*/

static void formula_item(int i, char *buf, void *ctx)
{
	const category_t *c = ctx;
	strcpy(buf, c->formulas[i].expr);
}

static void formula_foot(int i, char *buf, void *ctx)
{
	const category_t *c = ctx;
	strcpy(buf, c->formulas[i].name);
}

static void category_screen(const category_t *c, int *sel)
{
	while(1) {
		int i = list_menu(c->name, c->count, formula_item, formula_foot,
			(void *)c, sel, 0);
		if(i < 0) return;
		formula_screen(&c->formulas[i]);
	}
}

/*---------------------------------------------------------------------------
  Prevodnik jednotek
---------------------------------------------------------------------------*/

static void converter(int d)
{
	const dim_t *dm = &dims[d];
	char in[IN_LEN] = "1";
	int unit = 0, top = 0;
	int fresh = 1;  /* prvni stisk cislice prepise vychozi "1" */

	while(1) {
		dclear(C_WHITE);
		bar(0, dm->name);

		/* vstup */
		char val[COLS + 2];
		int ulen = strlen(dm->units[unit].name);
		int avail = COLS - 1 - ulen;
		input_view(in, 1, avail, val);
		highlight(1);
		text(0, 1, C_WHITE, val);
		text_right(1, C_WHITE, dm->units[unit].name);

		double x, si = 0;
		int ok = !eval_expr(in, &x);
		if(ok) si = unit_to_si(d, unit, x);

		int rows = 5;
		if(top > dm->count - rows) top = dm->count - rows;
		if(top < 0) top = 0;
		for(int r = 0; r < rows && top + r < dm->count; r++) {
			int u = top + r;
			const char *un = dm->units[u].name;
			int ul = strlen(un);
			char num[COLS + 1];
			if(ok) fmt_num(unit_from_si(d, u, si), 10, COLS - 1 - ul, num);
			else strcpy(num, "-");
			text(0, r + 2, C_BLACK, num);
			text_right(r + 2, C_BLACK, un);
		}
		footer("<>:jednotka ^v:posun");
		dupdate();

		key_event_t ev = getkey();
		const char *t = key_text(ev);
		if(t) {
			if(fresh) in[0] = 0;
			fresh = 0;
			input_append(in, t);
		}
		else if(ev.key == KEY_DEL) { input_backspace(in); fresh = 0; }
		else if(ev.key == KEY_ACON) { in[0] = 0; fresh = 0; }
		else if(ev.key == KEY_LEFT) unit = (unit + dm->count - 1) % dm->count;
		else if(ev.key == KEY_RIGHT) unit = (unit + 1) % dm->count;
		else if(ev.key == KEY_UP) top--;
		else if(ev.key == KEY_DOWN) top++;
		else if(ev.key == KEY_EXIT) return;
	}
}

/* Rozmery, ktere ma smysl prevadet (vic nez jedna jednotka) */
static int conv_dims[D_COUNT];
static int conv_count;

static void dim_item(int i, char *buf, void *ctx)
{
	(void)ctx;
	strcpy(buf, dims[conv_dims[i]].name);
}

static void converter_menu(void)
{
	static int sel = 0;
	conv_count = 0;
	for(int d = 0; d < D_COUNT; d++)
		if(dims[d].count > 1 && d != D_RATIO) conv_dims[conv_count++] = d;

	while(1) {
		int i = list_menu("Prevod jednotek", conv_count, dim_item, NULL,
			NULL, &sel, 0);
		if(i < 0) return;
		converter(conv_dims[i]);
	}
}

/*---------------------------------------------------------------------------
  Konstanty a napoveda
---------------------------------------------------------------------------*/

static void constants_screen(void)
{
	int top = 0;
	const int per_page = 3;

	while(1) {
		dclear(C_WHITE);
		bar(0, "Konstanty");
		for(int r = 0; r < per_page && top + r < constant_count; r++) {
			const constant_t *c = &constants[top + r];
			char line[48];
			copy_n(line, c->sym, 4);
			strcat(line, " ");
			strcat(line, c->desc);
			line[COLS] = 0;
			text(0, 1 + 2 * r, C_BLACK, line);

			char num[24];
			int ul = strlen(c->unit);
			fmt_num(c->value, 10, COLS - 2 - ul, num);
			strcpy(line, "=");
			strcat(line, num);
			strcat(line, " ");
			strcat(line, c->unit);
			text_right(2 + 2 * r, C_BLACK, line);
		}
		footer("^v:posun  EXIT:zpet");
		dupdate();

		int k = getkey().key;
		if(k == KEY_UP && top > 0) top--;
		else if(k == KEY_DOWN && top < constant_count - per_page) top++;
		else if(k == KEY_EXIT || k == KEY_EXE || k == KEY_LEFT) return;
	}
}

static const char *help_lines[] = {
/*   123456789012345678901 */
	"Vyber vzorec. Zadej",
	"vsechny veliciny az",
	"na jednu, kterou nech",
	"prazdnou (?) a stisk-",
	"ni EXE. Program ji",
	"dopocita, at je ve",
	"vzorci kdekoli.",
	"",
	"OVLADANI VZORCE",
	"^ v    vyber veliciny",
	"< >    zmena jednotky",
	"0-9 . EXP (-)  cislo",
	"+ - x / ^ x2 ( )",
	"       i jednoduchy",
	"       vypocet (2pi)",
	"SHIFT EXP   pi",
	"SHIFT x2    odmocnina",
	"DEL    smaze znak",
	"AC, F1 smaze velicinu",
	"F2     vse od zacatku",
	"EXE,F6 vypocitat",
	"EXIT   zpet",
	"",
	"VYSLEDEK",
	"< >    jina jednotka",
	"^ v    vyber reseni",
	"     (je-li jich vic)",
	"",
	"Vic reseni ma napr.",
	"kvadraticka rovnice",
	"pro cas nebo sikmy",
	"vrh (dva uhly).",
	"Vyjde-li jen zaporne",
	"reseni (napr. cas),",
	"program na to upozor-",
	"ni: obvykle je chyba",
	"ve znamenku zadani.",
	"",
	"Uhly: stupne i rad.",
	"Teplota: K, C nebo F.",
	"Vse vyber sipkami.",
	"",
	"KONSTANTY VE VZORCICH",
	"kap  6.6743E-11",
	"k    8.9875517923E9",
	"eps0 8.8541878128E-12",
	"c    299792458",
	"h    6.62607015E-34",
	"R    8.314462618",
	"NA   6.02214076E23",
	"g zadavas sam (9.81)",
};

static void help_screen(void)
{
	int n = sizeof(help_lines) / sizeof(help_lines[0]);
	int top = 0, rows = 7;
	while(1) {
		dclear(C_WHITE);
		bar(0, "Napoveda");
		for(int r = 0; r < rows && top + r < n; r++) {
			char line[COLS + 1];
			copy_n(line, help_lines[top + r], COLS);
			text(0, r + 1, C_BLACK, line);
		}
		dupdate();
		int k = getkey().key;
		if(k == KEY_UP && top > 0) top--;
		else if(k == KEY_DOWN && top < n - rows) top++;
		else if(k == KEY_EXIT || k == KEY_EXE || k == KEY_LEFT) return;
	}
}

/*---------------------------------------------------------------------------
  Hlavni menu
---------------------------------------------------------------------------*/

static void main_item(int i, char *buf, void *ctx)
{
	(void)ctx;
	buf[0] = '1' + i;
	buf[1] = ':';
	buf[2] = 0;
	if(i < category_count) strcat(buf, categories[i].name);
	else if(i == category_count) strcat(buf, "Prevod jednotek");
	else if(i == category_count + 1) strcat(buf, "Konstanty");
	else strcat(buf, "Napoveda");
}

int main(void)
{
	int sel = 0;
	int cat_sel[8] = { 0 };

	while(1) {
		int i = list_menu("RESIC VZORCU", category_count + 3, main_item,
			NULL, NULL, &sel, 1);
		if(i < 0) {
			/* EXIT v hlavnim menu: navrat do menu kalkulacky,
			   po opetovnem spusteni pokracujeme zde */
			gint_osmenu();
			continue;
		}
		if(i < category_count) category_screen(&categories[i], &cat_sel[i]);
		else if(i == category_count) converter_menu();
		else if(i == category_count + 1) constants_screen();
		else help_screen();
	}
	return 1;
}
