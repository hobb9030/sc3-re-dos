/* SC3.EXE 0x69D30 (see tctx.h): text_context_putc - one character to the current text
   context. */
#include "tctx.h"

void text_context_putc(int c)
{
    c &= 0xFF;
    text_context_write(text_ctx_cur, (unsigned char *)&c);
}
