/* Drawing and measuring part of a string, SC3.EXE 0x696B0-0x696E6 (module of
   tctx.c). */
#include "tctx.h"

void draw_text_range(unsigned char *s, unsigned char *e)
{
    unsigned char c;

    if (s < e) {
        c = *e;
        *e = 0;
        draw_text(s);
        *e = c;
    }
}

int text_width_range(unsigned char *s, unsigned char *e)
{
    unsigned char c;
    int w;

    if (s <= e) {
        c = *e;
        *e = 0;
        w = text_width(s);
        *e = c;
        return w;
    }
    return 0;
}
