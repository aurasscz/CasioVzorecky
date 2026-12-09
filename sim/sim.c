/* Jednoduchy simulator displeje fx-9860G pro PC.

   Nahrazuje funkce gint, ktere add-in pouziva. Klavesy se zadavaji jako
   argumenty programu (napr. "1 DOWN EXE 3 6 EXE F6"), SHIFT jako "S+EXP".
   Argument "@nazev" ulozi aktualni obrazovku do nazev.pbm. Po vycerpani
   klaves se ulozi posledni obrazovka do final.pbm a program skonci. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gint/display.h"
#include "gint/keyboard.h"
#include "gint/gint.h"
#include "font.h"
#include "keynames.h"

static unsigned char vram[64][128];
static unsigned char screen[64][128];
static char **script;
static int script_len, script_pos;
static const char *outdir = ".";

static void px(int x, int y, int c)
{
	if(x < 0 || x >= 128 || y < 0 || y >= 64 || c == C_NONE) return;
	if(c == C_INVERT) vram[y][x] ^= 1;
	else vram[y][x] = (c == C_BLACK || c == C_DARK);
}

void dclear(int color)
{
	for(int y = 0; y < 64; y++)
		for(int x = 0; x < 128; x++) px(x, y, color);
}

void drect(int x1, int y1, int x2, int y2, int color)
{
	for(int y = y1; y <= y2; y++)
		for(int x = x1; x <= x2; x++) px(x, y, color);
}

void drect_border(int x1, int y1, int x2, int y2, int fill, int w, int border)
{
	drect(x1 + w, y1 + w, x2 - w, y2 - w, fill);
	drect(x1, y1, x2, y1 + w - 1, border);
	drect(x1, y2 - w + 1, x2, y2, border);
	drect(x1, y1, x1 + w - 1, y2, border);
	drect(x2 - w + 1, y1, x2, y2, border);
}

void dhline(int y, int color)
{
	drect(0, y, 127, y, color);
}

void dtext(int x, int y, int fg, const char *s)
{
	for(; *s; s++, x += 6) {
		unsigned char c = (unsigned char)*s;
		if(c >= 128) c = '?';
		for(int j = 0; j < 7; j++)
			for(int i = 0; i < 5; i++)
				if(font[c][j] & (1 << (4 - i))) px(x + i, y + j, fg);
	}
}

void dupdate(void)
{
	memcpy(screen, vram, sizeof screen);
}

static void save(const char *name)
{
	char path[512];
	snprintf(path, sizeof path, "%s/%s.pbm", outdir, name);
	FILE *f = fopen(path, "w");
	if(!f) { perror(path); exit(1); }
	fprintf(f, "P1\n128 64\n");
	for(int y = 0; y < 64; y++) {
		for(int x = 0; x < 128; x++) fputc(screen[y][x] ? '1' : '0', f);
		fputc('\n', f);
	}
	fclose(f);
}

key_event_t getkey(void)
{
	while(1) {
		if(script_pos >= script_len) {
			save("final");
			exit(0);
		}
		char *tok = script[script_pos++];
		if(tok[0] == '@') {
			save(tok + 1);
			continue;
		}
		key_event_t ev = { 0, 0, 0, 0 };
		if(!strncmp(tok, "S+", 2)) { ev.shift = 1; tok += 2; }
		for(size_t i = 0; i < sizeof keynames / sizeof keynames[0]; i++)
			if(!strcmp(keynames[i].name, tok)) {
				ev.key = keynames[i].key;
				return ev;
			}
		fprintf(stderr, "neznama klavesa: %s\n", tok);
		exit(1);
	}
}

void gint_osmenu(void)
{
	save("final");
	exit(0);
}

int addin_main(void);

int main(int argc, char **argv)
{
	if(argc > 2 && !strcmp(argv[1], "-o")) {
		outdir = argv[2];
		argc -= 2;
		argv += 2;
	}
	script = argv + 1;
	script_len = argc - 1;
	addin_main();
	return 0;
}
