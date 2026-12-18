/* Draft (not matching yet): text output of the text contexts, SC3.EXE 0x696F0-0x6A7AE. Height of
   word-wrapped text, writing with wrapping and "- MORE -", putc and a printf of its own.
   text_msgbox: the original keeps two copies of text_box_close(); return key; (mouse
   and key paths), wcc386 merges them; break / while / do / goto loop shapes do not help.
   Tried (rewrite round, 24.11): both returns inside for(;;) with no code after it,
   while (!mouse_buttons()), break from both arms, a done flag, a second local k for
   the key path, key = key_get() tested inline; permute.py 8 rounds - all merge.
   text_wrap_height (0x696F0): 137 -> 4 lines (rewrite round 24.11): the word scan as one
   `for (e = p; *e && *e != ' ' && ...; e++) ;`; three memory locals lim/full/part computed
   after text_width_range (lim = avail - half, full = lim - half, part = lim - cx), the
   char loop bounded by a separate register local t = part; `wdt ^= wdt` (the original's
   `xor edx, eax` with edx = eax); `p = ++e` in the cases (with `p = e + 1` wcc386 hoists
   the lea before the switch); the space case `if (sw <= ...) cx += sw; else {...}`; the
   declaration order of the int list. Left: the scan loop's char temps (original cl/ch,
   ours dh/cl): `*e != 0`, while, break forms, avail before the `if` - no change; permute.py
   8 rounds - none.
   Tried (wave 4, 24.11) for the scan loop: 150 declaration orders (pointers before/after the
   ints), `while (*p)` as the outer loop, while/for/break forms of the scan - all >= 4.
   text_box_open (0x6A4E0): 52 -> 13 -> 8 lines: x1/y1 as `?:`, declaration order
   (n, old, w, h, lw, x1, y1, x2, y2); text_printf declared WITHOUT __cdecl (wave 4: the
   original keeps old in edx across the call, i.e. the default convention, as in tinline.c
   and the definition in txtwip2.c); `y2 = h + y1` (gives the load of text_box_depth into
   ebx). Left: y2 is kept in esi and stored after draw_begin (original: y2 = eax stored before
   the call, x2 in a fresh edx by `lea`). Tried (wave 4): x2/y2 forms and their places
   around x1/y1/draw_begin (20+), x2/y2 as expressions in the calls (worse), 200 declaration
   orders - all >= 8. */
#include <stdarg.h>
#include "../tctx.h"
#include "../sprite.h"

extern int tab_width;
extern int cursor_h, cursor_half_w;

unsigned char *text_get(char __far *s);
int  text_width_range(signed char *s, signed char *e);
int  char_width(int c);

int text_wrap_height(char *s, int x, int y, int w)
{
    signed char *p, *e;
    int lines, cx, wdt, t, full, avail, part, lim, rem, sw;

    lines = 1;
    cx = cursor_half_w;
    p = (signed char *)text_get(s);
    if (*p) {
        avail = w - x;
        do {
            for (e = p; *e && *e != ' ' && *e != '\t' && *e != '\n' && *e != '\v' && *e != '-'; e++)
                ;
            if (*e == '-')
                e++;
            wdt = text_width_range(p, e);
            lim = avail - cursor_half_w;
            full = lim - cursor_half_w;
            part = lim - cx;
            if (wdt > full) {
                wdt ^= wdt;
                t = part;
                for (e = p; *e && wdt + char_width(*e) <= t; e++)
                    wdt += char_width(*e);
            } else if (wdt > part) {
                lines++;
                cx = cursor_half_w;
            }
            cx += wdt;
            rem = avail - cx;
            switch ((unsigned char)*e) {
            case '\t':
                p = ++e;
                if (rem - cursor_half_w > tab_width)
                    cx = tab_width * ((cx - cursor_half_w) / tab_width + 1) + cursor_half_w;
                break;
            case '\n':
            case '\v':
                cx = cursor_half_w;
                p = ++e;
                lines++;
                break;
            case ' ':
                p = ++e;
                sw = char_width(' ');
                if (sw <= rem - cursor_half_w)
                    cx += sw;
                else {
                    cx = cursor_half_w;
                    lines++;
                }
                break;
            default:
                p = e;
            }
        } while (*p);
    }
    return cursor_h * lines + y;
}

/* text_msgbox (0x6A450): the original keeps two copies of the exit (close, return), wcc386
   merges them; text_box_open (0x6A4E0): register choice (see the top). */
extern int text_box_depth, text_box_cursor;
extern int text_box_ctx[1];
extern struct sprite text_box_bg[1];
extern int cursor_w;
void palette_init_grey(void);
int  vsprintf(char *buf, const char *fmt, va_list ap);
int  mouse_buttons(void);
int  key_pressed(void);
int  key_get(void);
int  text_cursor_set_visible(int v);
int  set_text_outline_color(int c);
int  push_text_context(int x1, int y1, int x2, int y2);
void push_draw_origin(short x, short y);
void pop_draw_origin(void);
void text_printf(char *fmt, ...);   /* default convention: the original keeps old in edx across the call */
void text_box_close(void);
int text_box_open(int x, int y, char *fmt, ...);

int text_msgbox(char *fmt, ...)
{
    char buf[0x200];
    va_list ap;
    int key;

    palette_init_grey();
    va_start(ap, fmt);
    vsprintf(buf, fmt, ap);
    va_end(ap);
    text_box_open(-1, -1, buf);
    key = 0;
    for (;;) {
        if (mouse_buttons()) {
            text_box_close();
            return key;
        }
        if (key_pressed())
            key = key_get();
        if (key)
            break;
    }
    text_box_close();
    return key;
}

int text_box_open(int x, int y, char *fmt, ...)
{
    char buf[0x200];
    signed char *p;
    int n, old, w, h, lw, x1, y1, x2, y2;

    if (text_box_depth >= 1)
        text_box_close();
    vsprintf(buf, fmt, (char **)(&fmt + 1));
    if (text_ctx_count == 10)
        return -1;
    load_font(1);
    set_text_colors(15, -1);
    w = 0;
    h = 0;
    lw = 0;
    for (p = (signed char *)buf; *p; p++) {
        if (*p == '\n' || *p == '\v') {
            h += cursor_h;
            lw = 0;
        } else {
            lw += char_width(*p);
            if (lw > w)
                w = lw;
        }
    }
    h += cursor_h * 2 + 1;
    w += cursor_w;
    x1 = x < 0 ? (639 - w) / 2 : cursor_w * x;
    y1 = y < 0 ? (479 - h) / 3 : y * cursor_h;
    y2 = h + y1;
    x2 = w + x1;
    draw_begin();
    if (text_box_depth == 0)
        text_box_cursor = text_cursor_set_visible(0);
    else
        text_cursor_set_visible(0);
    push_draw_origin(0, 0);
    text_box_bg[text_box_depth] = sprite_init();
    capture_rect(&text_box_bg[text_box_depth], x1, y1, x2, y2);
    pop_draw_origin();
    n = push_text_context(x1, y1, x2, y2);
    draw_box(x1, y1, x2, y2, 0x24);
    old = text_ctx_cur;
    text_ctx_cur = n;
    text_printf(buf);
    text_ctx_cur = old;
    text_box_ctx[text_box_depth++] = n;
    draw_end();
    set_text_outline_color(-1);
    return n;
}

