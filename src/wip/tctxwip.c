/* Drafts of the text context module (SC3.EXE 0x68F10-0x6A7AE), not matching yet:
   push_text_context (0x68F40) matches with the pragma below and this order of stores;
   text_context_newline (0x69520): 110 -> 46 lines (--exact, rewrite round 24.11) with
   `return 0` instead of a `ret` local: that alone gives the original's argument code for
   scroll_rect_up (cursor_h through a stack slot). Left: the original keeps n in ebp and
   bottom in a stack slot and stores the 0 it returns in a stack slot ([esp+4], mov eax,
   [esp+4] at the end) right after the ctx_cur_x store - as if a `ret` local lived in memory;
   with a `ret` local (any of 120 declaration orders, assigned at the top, twice, in an inner
   block) ret takes ebp and the scroll call changes. Also tried: bottom re-read from
   ctx_bottom[n] at each use (8 combos), x first, return in each branch.
   Not decompiled yet: text_wrap_height (0x696F0), text_context_write (0x69870),
   text_context_putc (0x69D30), text_printf (0x69D60) and the helpers after it up
   to 0x6A7A9. */
#include "../tctx.h"

/* sub_079b80 takes its arguments on the stack but saves ecx/edx (not __cdecl): with
   __cdecl n cannot stay in ecx across the call. Move this to tctx.h with the function. */
#pragma aux sub_079b80 "_*" parm caller [] modify [eax];

int text_context_newline(int n)
{
    int x, y, top, bottom;

    bottom = ctx_bottom[n];
    top = ctx_y[n];
    x = ctx_left[n] + cursor_half_w;
    if (bottom - top - cursor_h * 2 < ctx_cur_y[n])
        scroll_rect_up(cursor_h, ctx_x[n] + cursor_half_w, cursor_half_h + top, ctx_w[n] - 1,
                       bottom - cursor_half_h);
    else
        ctx_cur_y[n] += cursor_h;
    ctx_cur_x[n] = cursor_half_w;
    if (bottom - top - cursor_h * 2 < ctx_cur_y[n]) {
        y = top + ctx_cur_y[n];
        if (ctx_more[n] >= cursor_h) {
            ctx_more[n] -= cursor_h;
        } else if (ctx_more[n] != -1) {
            ctx_more[n] = ctx_cur_y[n] - cursor_half_h - cursor_h;
            set_text_pos(x, y);
            draw_text(dat_0ac4a8);
            draw_end();
            while (!poll_event())
                ;
            poll_key();
            draw_begin();
            set_color(text_bg < 0 ? 0 : text_bg);
            fill_rect(2, x, y, text_width(dat_0ac4a8) + x - 1, y + cursor_h - 1);
        }
    } else {
        y = top + ctx_cur_y[n];
    }
    set_text_pos(x, y);
    return 0;
}
