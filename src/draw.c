/* Current point, SC3.EXE 0x6D380-0x6D3AF (start of the drawing module; draw_line
   and fill_rect_engine are in wip/drawwip.c, the rest in drawpix.c). */
#include "draw.h"

int move_to(short x, short y)
{
    line_x = x;
    line_y = y;
    return 0;
}

int line_to(short x, short y)
{
    draw_line(line_x, line_y, x, y);
    return 0;
}
