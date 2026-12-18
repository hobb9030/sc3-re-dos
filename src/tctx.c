/* text_contexts_reset, SC3.EXE 0x68F10-0x68F30 (start of the text context
   module; the rest is in tctxsel.c, tctxrng.c and wip/tctxwip.c). A loop that
   zeroes an int array becomes a call of __STOSD, memset() does not. */
#include "tctx.h"

void text_contexts_reset(void)
{
    int i;

    text_ctx_count = 0;
    for (i = 0; i < 10; i++)
        ctx_w[i] = 0;
    sub_079a00();
}
