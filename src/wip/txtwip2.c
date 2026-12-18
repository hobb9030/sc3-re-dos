/* Draft: text output of the text contexts, SC3.EXE 0x69870-0x6A450 (module of tctx.c):
   text_context_write (0x69870) - word-wrapped output into a context, and
   text_printf (0x69D60) - a printf of its own over text_context_write, with
   text_input_line (0x6A250, tinline.c) - a line input after it.
   text_context_putc (0x69D30) lies between them (tctxputc.c; copied here only to keep
   the offsets for try.py). Behaviour checked against the original in unicorn
   (text_context_write 1000 runs, text_printf 1000 runs with sprintf stubbed).
   Not matching yet:
   - text_context_write: 43 bytes - registers (x is in ebp in the original, edx here)
     and two stack slots swapped (top / a compiler copy of n*4); the word scan loop has
     the same char temp difference as text_wrap_height (original cl/ch, ours dh/cl).
     Tried (rewrite round, 24.11): 720 declaration orders, x as `ctx_cur_x[n] = x = ...`,
     `x = ctx_cur_x[n] += w`, count before x - no change (32 lines);
   - text_printf: register allocation (the original keeps width and the isdigit
     result in memory and i+1 / q+1 in registers), the shared heads of the va_arg
     branches follow from that;
   text_printf is a plain variadic function (it saves ebx/ecx/edx), not __cdecl:
   its public name is text_printf_, while some files declare it __cdecl
   (_text_printf). dos_close (0x6A7A9) is not game code: it is the CRT module
   "close" of CLIB3R.LIB (close_: jmp __close_). 
   Tried (rewrite round wave 4, 24.11): text_context_write - no x (ctx_cur_x[n] += w and
   reload in the tab case), `w` reused as x, `x = ctx_cur_x[n] += w`, `x = ctx_cur_x[n]; x += w`
   - all 67..120 lines (worse). text_printf: 120 declaration orders of i, k, width, d, left
   (one int per line): best 313 -> 301 (kept), i still stays in memory (the original keeps
   it in ebp and width in memory). */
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

/* Writes s at the cursor of context n: words that do not fit go to the next line,
   a word wider than the line is cut, '\t' moves to the next tab stop, '\n'/'\v' start
   a new line ("- MORE -" in text_context_newline may stop the output). A buffering
   context keeps a short unfinished word in ctx_buf for the next call. Returns the
   number of character cells written. */
int text_context_write(int n, unsigned char *s)
{
    char buf[128];
    int top, cursor, left, count;
    signed char *p, *e;
    int w, avail, x;

    if (n < 0 || n >= text_ctx_count)
        return 0;
    draw_begin();
    cursor = text_cursor_set_visible(0);
    if (ctx_dirty[n]) {
        strcpy(buf, ctx_buf[n]);
        strcat(buf, (char *)s);
        ctx_buf[n][0] = 0;
        p = (signed char *)buf;
    } else
        p = (signed char *)s;
    left = ctx_left[n];
    top = ctx_y[n];
    load_font(ctx_font[n]);
    set_text_colors(ctx_fg[n], ctx_bg[n]);
    set_text_pos(left + ctx_cur_x[n], top + ctx_cur_y[n]);
    count = 0;
    if (*p) {
        do {
            for (e = p; *e && *e != ' ' && *e != '\t' && *e != '\n' && *e != '\v' && *e != '-'; e++)
                ;
            if (*e == 0 && ctx_dirty[n])
                break;
            if (*e == '-')
                e++;
            w = text_width_range((unsigned char *)p, (unsigned char *)e);
            avail = ctx_w[n] - left - cursor_half_w;
            if (w > avail - cursor_half_w) {
                avail -= ctx_cur_x[n];
                w = 0;
                for (e = p; *e && w + char_width(*e) <= avail; e++)
                    w += char_width(*e);
            } else {
                avail -= ctx_cur_x[n];
                if (w > avail) {
                    count += avail / cursor_w;
                    if (text_context_newline(n))
                        goto out;
                }
            }
            draw_text_range((unsigned char *)p, (unsigned char *)e);
            x = ctx_cur_x[n] + w;
            ctx_cur_x[n] = x;
            count += e - p;
            switch ((unsigned char)*e) {
            case '\t':
                p = ++e;
                if (ctx_w[n] - left - x - cursor_half_w > tab_width) {
                    w = tab_width * ((ctx_cur_x[n] - cursor_half_w) / tab_width + 1);
                    ctx_cur_x[n] = cursor_half_w + w;
                    count += w / cursor_w;
                    set_text_pos(left + ctx_cur_x[n], top + ctx_cur_y[n]);
                }
                break;
            case '\n':
            case '\v':
                e++;
                w = text_context_newline(n);
                p = e;
                if (w)
                    goto out;
                break;
            case ' ':
                w = char_width(' ');
                avail = ctx_w[n] - left - ctx_cur_x[n] - cursor_half_w;
                p = ++e;
                if (w <= avail) {
                    draw_text((unsigned char *)dat_0ac4b4);
                    ctx_cur_x[n] += w;
                    count++;
                } else {
                    if (text_context_newline(n))
                        goto out;
                }
                break;
            default:
                p = e;
            }
        } while (*p);
    }
    /* e is not set when s is empty: as in the original */
    if (p < e) {
        if (ctx_dirty[n] && (unsigned)(e - p) < 16) {
            strcpy(ctx_buf[n], (char *)p);
        } else {
            draw_text((unsigned char *)p);
            ctx_cur_x[n] += text_width((unsigned char *)p);
            count += e - p;
        }
    }
    if (ctx_w[n] - left - cursor_half_w <= ctx_cur_x[n] && cursor)
        text_context_newline(n);
out:
    set_text_pos(left + ctx_cur_x[n], top + ctx_cur_y[n]);
    text_cursor_set_visible(cursor);
    draw_end();
    return count;
}

/* text_context_putc (0x69D30) is in tctxputc.c; a copy here keeps the offsets of the module. */
void text_context_putc(int c)
{
    c &= 0xFF;
    text_context_write(text_ctx_cur, (unsigned char *)&c);
}

/* printf to the current text context: %[-+][width][.prec][F|N|h|l|L]c with c of
   "cdiouxXps" goes through sprintf; %s strings go through text_get (unless N) and are
   cut at spaces and line ends; other text is collected in out[] and written in pieces
   that break after ' ', '-', '\n' or '\v'. */
void text_printf(signed char *fmt, ...)
{
    char out[80];
    signed char spec[16];
    int near_, lng, far_;
    va_list ap;
    signed char *fmt0;
    char save;
    int len, pad, brk;
    int i;
    int d;
    int k;
    int width;
    int left;
    signed char *q;
    signed char *s;

    if (text_ctx_cur < 0)
        return;
    fmt0 = fmt;
    fmt = (signed char *)text_get((char *)fmt);
    if (fmt == 0) {
        text_context_write(text_ctx_cur, (unsigned char *)dat_0ac4b8);
        return;
    }
    if (*fmt == 0) {
        text_context_write(text_ctx_cur, (unsigned char *)dat_0ac4c0);
        return;
    }
    va_start(ap, fmt);
    brk = -1;
    k = 0;
    for (i = 0; fmt[i]; i++) {
        if (fmt[i] == '%') {
            far_ = 0;
            near_ = 0;
            lng = 0;
            if (k > 0) {
                out[k] = 0;
                text_context_write(text_ctx_cur, (unsigned char *)out);
                k = 0;
            }
            out[0] = 0;
            q = spec;
            *q++ = fmt[i++];
            left = 0;
            switch (fmt[i]) {
            case '-':
                left = 1;
            case '+':
                *q++ = fmt[i++];
            }
            width = 0;
            while ((d = isdigit(fmt[i])) != 0) {
                width = width * 10 + fmt[i] - '0';
                *q++ = fmt[i++];
            }
            if (fmt[i] == '.') {
                *q++ = fmt[i++];
                while (isdigit(fmt[i]))
                    *q++ = fmt[i++];
            }
            switch (fmt[i]) {
            case 'F':
                far_ = 1;
                *q = fmt[i];
                q++;
                i++;
                break;
            case 'N':
                near_ = 1;
                *q = fmt[i];
                q++;
                i++;
                break;
            case 'L':
            case 'h':
            case 'l':
                lng = 1;
                *q++ = fmt[i++];
                break;
            }
            *q++ = fmt[i];
            *q = 0;
            switch (fmt[i]) {
            case 'X':
            case 'c':
            case 'd':
            case 'i':
            case 'o':
            case 'u':
            case 'x':
                if (lng)
                    sprintf(out, (char *)spec, va_arg(ap, long));
                else
                    sprintf(out, (char *)spec, va_arg(ap, int));
                if (out[0])
                    text_context_write(text_ctx_cur, (unsigned char *)out);
                break;
            case 'p':
                sprintf(out, (char *)spec, va_arg(ap, void *));
                if (out[0])
                    text_context_write(text_ctx_cur, (unsigned char *)out);
                break;
            case 's':
                if (far_ || near_)
                    s = va_arg(ap, signed char *);
                else
                    s = va_arg(ap, signed char *);
                if (!near_)
                    s = (signed char *)text_get((char *)s);
                if (s) {
                    len = strlen((char *)s);
                    if (!left && len < width) {
                        pad = width - len;
                        while (pad-- >= 0)              /* one space too many: as in the original */
                            text_context_putc(' ');
                        k = 0;      /* only here: k keeps its value (0, or -2 after a %-Ns
                                       with padding) otherwise - as in the original */
                    }
                    while (*s) {
                        out[k++] = *s++;
                        switch ((unsigned char)*s) {
                        case 0:
                        case '\n':
                        case '\v':
                        case ' ':
                            break;
                        default:
                            if (k < sizeof(out) - 1)
                                continue;
                        }
                        out[k] = 0;
                        text_context_write(text_ctx_cur, (unsigned char *)out);
                        k = 0;
                    }
                    if (left && len < width) {
                        /* the index of out[] serves as the counter: it is left at -2, and
                           the next character of fmt writes out[-2] - as in the original */
                        k = width - len;
                        while (k-- >= 0)
                            text_context_putc(' ');
                    }
                }
                if (!near_)
                    fmt = (signed char *)text_get((char *)fmt0);   /* the text of s may have replaced it */
                break;
            }
            if (strchr(dat_0ac4c4, fmt[i]))
                continue;
        }
        if (k >= sizeof(out) - 1) {
            if (brk >= 0) {
                save = out[brk];
                out[brk] = 0;
            } else
                out[k] = 0;
            text_context_write(text_ctx_cur, (unsigned char *)out);
            if (brk >= 0) {
                out[brk] = save;
                k -= brk;
                memmove(out, out + brk, k);
            } else
                k = 0;
            brk = -1;
        }
        out[k++] = fmt[i];
        switch (fmt[i]) {
        case ' ':
        case '-':
        case '\n':
        case '\v':
            brk = k;
        }
    }
    if (k > 0) {
        out[k] = 0;
        text_context_write(text_ctx_cur, (unsigned char *)out);
    }
}
