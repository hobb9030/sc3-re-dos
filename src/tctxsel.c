/* Text contexts, SC3.EXE 0x69030-0x6951C (module of tctx.c): colours and font,
   frame, closing, activation, origin and cursor, selection, buffered text,
   the - MORE - pause, margins. */
#include "tctx.h"

void set_text_context(int n, int font, int fg, int bg)
{
    if (n < 0 || n >= text_ctx_count)
        return;
    ctx_font[n] = font;
    ctx_fg[n] = fg;
    ctx_bg[n] = bg;
    load_font(font);
    set_text_colors(fg, bg);
}

void text_context_box(int n, int flags)
{
    if (n < 0 || n >= text_ctx_count)
        return;
    draw_box(ctx_x[n], ctx_y[n], ctx_w[n], ctx_bottom[n], flags);
}

void pop_text_context(int n)
{
    int old, i;

    if (n < 0 || n >= text_ctx_count)
        return;
    sub_07b420(n);
    sub_079cc0(n, 0);
    old = text_ctx_cur;
    text_ctx_cur = n;
    if (text_ctx_cur == n)
        text_ctx_cur = -1;
    else
        text_ctx_cur = old;
    text_ctx_count = 0;
    ctx_w[n] = 0;
    for (i = 0; i < 10; i++)
        if (ctx_w[i])
            text_ctx_count = i + 1;
}

void text_contexts_close(int clear)
{
    int i;

    if (clear)
        clear_screen(0);
    for (i = 0; i < text_ctx_count; i++) {
        text_ctx_cur = i;
        ctx_w[i] = 0;
        sub_07b420(i);
        sub_079cc0(i, 0);
    }
    text_ctx_count = 0;
    text_ctx_cur = -1;
}

void text_context_restore(int n)
{
    int old;

    if (n < 0)
        n = text_ctx_cur;
    if (n < 0 || n >= text_ctx_count)
        return;
    load_font(ctx_font[n]);
    ctx_cur_x[n] = cursor_half_w;
    ctx_cur_y[n] = cursor_half_h;
    ctx_more[n] = -1;
    old = sub_079a70(ctx_bg[n]);
    sub_079e80(n, 0);
    sub_079a70(old);
}

void text_context_activate(int n)
{
    int old;

    if (n < 0)
        n = text_ctx_cur;
    if (n < 0 || n >= text_ctx_count)
        return;
    load_font(ctx_font[n]);
    ctx_cur_x[n] = cursor_half_w;
    ctx_cur_y[n] = cursor_half_h;
    ctx_more[n] = -1;
    old = sub_079a70(ctx_bg[n]);
    sub_079f40(n, 0);
    sub_079a70(old);
}

void text_context_get_origin(int n, int *x, int *y)
{
    if (n < 0 || n >= text_ctx_count) {
        *x = 0;
        *y = 0;
        return;
    }
    *x = ctx_x[n];
    *y = ctx_y[n];
}

void text_context_get_cursor(int n, int *x, int *y)
{
    if (n < 0 || n >= text_ctx_count) {
        *x = 0;
        *y = 0;
        return;
    }
    *x = ctx_cur_x[n];
    *y = ctx_cur_y[n];
}

void text_context_set_indent(int n, int x, int y)
{
    if (n < 0)
        n = text_ctx_cur;
    if (n < 0 || n >= text_ctx_count)
        return;
    ctx_cur_x[n] = x;
    ctx_cur_y[n] = y;
    set_text_pos(ctx_left[n] + x, y + ctx_y[n]);
}

int text_context_select(int n)
{
    int old;

    if (n == -1)
        return text_ctx_cur;
    if (n < 0 || n >= text_ctx_count)
        return text_ctx_cur;
    old = text_ctx_cur;
    text_ctx_cur = n;
    load_font(ctx_font[n]);
    return old;
}

void text_context_mark(int on)
{
    if (text_ctx_cur >= 0 && on)
        ctx_dirty[text_ctx_cur] = 1;
}

int text_context_take(void)
{
    int d;

    if (text_ctx_cur < 0)
        return 0;
    d = ctx_dirty[text_ctx_cur];
    if (d) {
        text_context_flush();
        ctx_dirty[text_ctx_cur] = 0;
    }
    return d;
}

void text_context_flush(void)
{
    if (text_ctx_cur < 0 || ctx_dirty[text_ctx_cur] == 0)
        return;
    ctx_dirty[text_ctx_cur] = 0;
    text_context_write(text_ctx_cur, ctx_buf[text_ctx_cur]);
    ctx_buf[text_ctx_cur][0] = 0;
    ctx_dirty[text_ctx_cur] = 1;
}

void text_context_set_more(void)
{
    if (text_ctx_cur < 0)
        return;
    load_font(ctx_font[text_ctx_cur]);
    ctx_more[text_ctx_cur] = ctx_cur_y[text_ctx_cur] - cursor_half_h;
}

void text_context_no_more(void)
{
    if (text_ctx_cur < 0)
        return;
    ctx_more[text_ctx_cur] = -1;
}

void text_context_set_margins(int left, int right)
{
    if (text_ctx_cur < 0)
        return;
    load_font(ctx_font[text_ctx_cur]);
    text_context_flush();
    if (left >= 0) {
        left = left * cursor_w + ctx_x[text_ctx_cur];
        ctx_cur_x[text_ctx_cur] -= left - ctx_left[text_ctx_cur];
        if (ctx_cur_x[text_ctx_cur] < cursor_half_w)
            ctx_cur_x[text_ctx_cur] = cursor_half_w;
        ctx_left[text_ctx_cur] = left;
    }
    if (right >= 0)
        ctx_wrap[text_ctx_cur] = ctx_w[text_ctx_cur] - right * cursor_w;
}
