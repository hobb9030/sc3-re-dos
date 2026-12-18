/* Text contexts, SC3.EXE 0x6A250-0x6A44F: text_input_line (missed by Ghidra, no callers). Its
   "done" code is written after the for (;;) loop (the Esc case ends with goto done): wcc386
   places it after the Esc case, and the early "return 0" shares its epilogue. */
#include <string.h>
#include <stdarg.h>
#pragma pack(1)

extern int text_ctx_count;
extern int text_ctx_cur;
extern int ctx_cur_x[10];
extern int ctx_cur_y[10];
extern char ctx_buf[10][16];
extern int ctx_left[10];
extern int ctx_y[10];
extern int ctx_dirty[10];
extern int ctx_w[10];
extern int ctx_bg[10];
extern int ctx_font[10];
extern int ctx_fg[10];
extern int tab_width;
extern int cursor_w, cursor_half_w;
extern char dat_0ac4b4[];               /* " " */
extern char dat_0ac4b8[];               /* "<NULL>\n" */
extern char dat_0ac4c0[];               /* "" */
extern char dat_0ac4c4[];               /* "cdiouxXps" */
extern signed char dat_0ae380[];        /* _IsTable of the C library */
#define isdigit(c) (dat_0ae380[(unsigned char)((c) + 1)] & 0x20)   /* as in <ctype.h> */

struct font;
struct font *load_font(int n);
void set_text_colors(int fg, int bg);
void set_text_pos(int x, int y);
int  text_width(unsigned char *s);
void draw_text(unsigned char *s);
int  char_width(unsigned c);
void draw_begin(void);
void draw_end(void);
int  text_cursor_set_visible(int v);
int  text_context_newline(int n);
void draw_text_range(unsigned char *s, unsigned char *e);
int  text_width_range(unsigned char *s, unsigned char *e);
unsigned char *text_get(char __far *id);
void text_context_putc(int c);
void text_printf(signed char *fmt, ...);
void text_context_get_cursor(int n, int *x, int *y);
void text_context_set_indent(int n, int x, int y);
void text_context_mark(int on);
int  text_context_take(void);
int  mouse_buttons(void);
int  key_pressed(void);
int  key_get(void);
int  sprintf(char *buf, char *fmt, ...);
void *memmove(void *dst, void *src, unsigned n);

/* 0x6A250, missed by Ghidra, no callers: edits the string buf (up to size - 1
   characters) at the cursor of the current text context. Enter or a mouse button
   ends it, Esc or Ctrl-C clear the text. Returns 1 for Enter, 0 for Esc, for a mouse
   button whether the text is not empty. */
int text_input_line(char *buf, int size)
{
    int x, y, vis, prev;
    char *p;
    int c, ok, max;

    if (text_ctx_count < 1)
        return 0;
    if (text_ctx_cur < 0)
        text_ctx_cur = text_ctx_count - 1;
    prev = text_context_take();
    text_printf((signed char *)buf);
    draw_begin();
    vis = text_cursor_set_visible(1);
    draw_end();
    ok = 0;
    for (p = buf; *p; p++)
        ;
    max = size - 1;
    for (;;) {
        if (mouse_buttons()) {
            ok = p > buf;
            goto done;
        }
        if (!key_pressed())
            continue;
        c = key_get();
        switch (c) {
        case '\r':
            ok = 1;
            goto done;
        case 3:
        case 27:
            draw_begin();
            text_cursor_set_visible(0);
            while (p > buf) {
                *--p = 0;
                text_context_get_cursor(text_ctx_cur, &x, &y);
                x -= cursor_w;
                text_context_set_indent(text_ctx_cur, x, y);
                text_context_putc(' ');
                text_context_set_indent(text_ctx_cur, x, y);
            }
            draw_end();
            goto done;
        case 8:
            if (p > buf) {
                *--p = 0;
                text_context_get_cursor(text_ctx_cur, &x, &y);
                x -= cursor_w;
                draw_begin();
                text_cursor_set_visible(0);
                text_context_set_indent(text_ctx_cur, x, y);
                text_context_putc(' ');
                text_context_set_indent(text_ctx_cur, x, y);
                text_cursor_set_visible(1);
                draw_end();
            }
            break;
        default:
            if (c >= ' ' && c < 0x7F && p - buf < max) {
                *p++ = c;
                *p = 0;
                text_context_putc(c);
            }
        }
    }
done:
    draw_begin();
    text_cursor_set_visible(vis);
    draw_end();
    text_context_mark(prev);
    return ok;
}
