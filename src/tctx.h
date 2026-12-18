/* Text contexts (windows for text output), SC3.EXE 0x68F10-0x6A7AE: tctx.c
   and the drafts in wip/tctxwip.c. Up to 10 contexts, each with a rectangle,
   a font, colours, a text cursor, margins, a 16-byte buffer and a "- MORE -"
   pause. */
#ifndef TCTX_H
#define TCTX_H

#include <string.h>
#include "font.h"

extern int text_ctx_count;
extern int text_ctx_cur;
extern int ctx_cur_x[10];
extern int ctx_cur_y[10];
extern int ctx_wrap[10];
extern char ctx_buf[10][16];
extern int ctx_left[10];
extern int ctx_y[10];
extern int ctx_dirty[10];
extern int ctx_bottom[10];
extern int ctx_x[10];
extern int ctx_w[10];
extern int ctx_bg[10];
extern int ctx_font[10];
extern int ctx_fg[10];
extern int ctx_more[10];
extern char dat_0ac4a8[];               /* "- MORE -" */

struct font *current_font(void);
void get_text_colors(int *fg, int *bg);
void set_text_colors(int fg, int bg);
void set_text_pos(int x, int y);
int  text_width(unsigned char *s);
void draw_box(int x1, int y1, int x2, int y2, int flags);
void scroll_rect_up(int dy, int x1, int y1, int x2, int y2);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
int  clear_screen(short color);
int  poll_event(void);
int  poll_key(void);
void draw_begin(void);
void draw_end(void);
void sub_079a00(void);
void __cdecl sub_079b80(int n, int x, int y, int w, int h, int a, int b);
void sub_079cc0(int n, int f);
void sub_079e80(int n, int f);
void sub_079f40(int n, int f);
int  sub_079a70(int c);
void sub_07b420(int n);

void text_context_flush(void);
unsigned char *text_context_write(int n, unsigned char *s);

#endif
