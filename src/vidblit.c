/* blit_raw, SC3.EXE 0x6CCB0-0x6CCFF (module of video.c). */
#include "video.h"

int blit_raw(short x1, short y1, short x2, short y2, struct surface *dst, short dx, short dy)
{
    draw_busy++;
    blit_engine(0, &screen_surface, x1, y1, x2, y2, dst, dx, dy);
    draw_busy--;
    return 0;
}
