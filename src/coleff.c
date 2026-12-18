/* The colony view, SC3.EXE 0x186F0-0x1886F: colony_draw_efficiency_panel. The unused label
   `row2` is a basic-block boundary: without it the scheduler hoists the moves of x/y above the
   sprintf call (wcc386 warns W118). */
#include "colview.h"

void colony_draw_efficiency_panel(void)
{
    char buf[80];
    int x;
    int y;

    load_font(2);
    sub_015170(0x1FA, 0x252, 0x1B0, 0x1DC, 3, 7);
    sub_015210(0x1FA, 0x252, 0x1B0, 0x1DC, 10, 1);
    draw_text_shadowed(0xF, 0x1FE, 0x1B4, dat_0a5f1c);
    x = cursor_w;
    x = x * 3 + 0x1FE;
    y = cursor_h + 0x1B6;
    sprintf(buf, dat_0a5f30, colony_view_colony->rate[0]);
    draw_text_shadowed(0xF, x, y, buf);
    y += cursor_h + 2;
    sprintf(buf, dat_0a5f40, colony_view_colony->rate[1]);
row2:   /* unused: needed for the instruction order of the original */
    draw_text_shadowed(0xF, x, y, buf);
    y += cursor_h + 2;
    sprintf(buf, dat_0a5f50, colony_view_colony->rate[2]);
    draw_text_shadowed(0xF, x, y, buf);
    y += cursor_h + 2;
    sprintf(buf, dat_0a5f60, colony_view_colony->rate[3]);
    draw_text_shadowed(0xF, x, y, buf);
}
