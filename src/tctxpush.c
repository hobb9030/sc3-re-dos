/* Text contexts, SC3.EXE 0x68F40-0x6902F: push_text_context. sub_079b80 takes its arguments
   on the stack but saves ecx/edx, so it is declared by the pragma below, not __cdecl; the stores
   go in the original order (ctx_bottom before ctx_left, ctx_more before ctx_dirty). */
#include "tctx.h"

/* sub_079b80 takes its arguments on the stack but saves ecx/edx (not __cdecl): with
   __cdecl n cannot stay in ecx across the call. Move this to tctx.h with the function. */
#pragma aux sub_079b80 "_*" parm caller [] modify [eax];

int push_text_context(int x, int y, int w, int h)
{
    int n;

    if (text_ctx_count == 10)
        return -1;
    n = text_ctx_count++;
    ctx_font[n] = current_font()->id;
    get_text_colors(&ctx_fg[n], &ctx_bg[n]);
    ctx_x[n] = x;
    ctx_y[n] = y;
    ctx_w[n] = w;
    ctx_bottom[n] = h;
    ctx_left[n] = x;
    ctx_wrap[n] = w;
    ctx_cur_x[n] = cursor_half_w;
    ctx_cur_y[n] = cursor_half_h;
    ctx_more[n] = -1;
    ctx_dirty[n] = 0;
    ctx_buf[n][0] = 0;
    sub_079b80(n, x, y, w, h, 1, 0);
    if (text_ctx_cur < 0)
        text_ctx_cur = n;
    return n;
}
