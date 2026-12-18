/* SC3.EXE 0x6A710-0x6A7A8 (see tctx.h): text_box_close - close the box of text_box_open
   (wip/tctxout.c) and restore the screen under it. */
#include <stdarg.h>
#include "tctx.h"
#include "sprite.h"

extern int text_box_depth, text_box_cursor;
extern int text_box_ctx[1];
extern struct sprite text_box_bg[1];
extern int cursor_w, cursor_h;
extern char dat_0ac4c0[];           /* "" */

void palette_init_grey(void);
int  vsprintf(char *buf, const char *fmt, va_list ap);
int  mouse_buttons(void);
int  key_pressed(void);
int  key_get(void);
int  char_width(int c);
struct font *load_font(int n);
int  text_cursor_set_visible(int v);
int  set_text_outline_color(int c);
int  push_text_context(int x1, int y1, int x2, int y2);
void pop_text_context(int n);
void push_draw_origin(short x, short y);
void pop_draw_origin(void);
void __cdecl text_printf(char *fmt, ...);

void text_box_close(void)
{
    if (text_box_depth <= 0)
        return;
    text_box_depth--;
    draw_begin();
    pop_text_context(text_box_ctx[text_box_depth]);
    push_draw_origin(0, 0);
    draw_sprite(&text_box_bg[text_box_depth]);
    sprite_free(&text_box_bg[text_box_depth]);
    pop_draw_origin();
    text_context_write(text_ctx_cur, (unsigned char *)dat_0ac4c0);
    if (text_box_depth == 0)
        text_cursor_set_visible(text_box_cursor);
    draw_end();
}
