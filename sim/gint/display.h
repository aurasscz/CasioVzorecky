/* Napodobenina gint/display.h pro simulator na PC */
#ifndef SIM_DISPLAY_H
#define SIM_DISPLAY_H
enum { C_WHITE = 0, C_LIGHT = 1, C_DARK = 2, C_BLACK = 3, C_NONE = 4,
       C_INVERT = 5 };
void dclear(int color);
void drect(int x1, int y1, int x2, int y2, int color);
void drect_border(int x1, int y1, int x2, int y2, int fill, int w, int border);
void dhline(int y, int color);
void dtext(int x, int y, int fg, const char *str);
void dupdate(void);
#endif
