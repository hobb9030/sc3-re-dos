/* The planet surface, SC3.EXE 0x1EDF0-0x1EF7F: four random corners, then the subdivision. The
   corners are stored through a macro without parentheses (MAP(x, y2 - 1) is
   plasma_map[x + y2 - 0x280]), as in the original. */
#include "plasma.h"

void plasma_map_init(void)
{
    unsigned short c[4];
    int i;
    int x2, y2;

    x2 = 0x254;
    y2 = 0x1DF;
    if (plasma_map) {
        memset(plasma_map, 0, 0x4B000);
        plasma_rough = plasma_scale * 8;
        for (i = 0; i < 4; i++)
            c[i] = ((sub_06171c() & 0x7FFF) / plasma_levels * (plasma_levels - 1) >> 7) + 1;
        MAP(0, 0xF0) = c[0];
        *get_pixel_addr(0, 0xF0) = c[0] / 8 + 0xC0;
        MAP(x2 - 1, 0xF0) = c[1];
        *get_pixel_addr(x2 - 1, 0xF0) = c[1] / 8 + 0xC0;
        MAP(x2 - 1, y2 - 1) = c[2];
        *get_pixel_addr(x2 - 1, y2 - 1) = c[2] / 8 + 0xC0;
        MAP(0, y2 - 1) = c[3];
        *get_pixel_addr(0, y2 - 1) = c[3] / 8 + 0xC0;
        plasma_depth = 0;
        plasma_map_generate(0, 0xF0, x2 - 1, y2 - 1);
    }
}
