/* The planet surface, drafts: plasma_map_build_palette (0x1E6E0: 32 colours from the temperature
   palette) - matches with `i * (span * 8)` (the induction step span*8 is made first);
   plasma_map_generate (0x1E900: the diamond-square step).
   Rewrite round, wave 4 (24.11): plasma_map_generate rewritten from the asm, 450 -> 169: one
   `v` for the four edge points and a running `sum += v` (the original adds each into ecx),
   `v = R >> 18; v += (MAP + MAP + 1) >> 1;` as two statements (the random part is computed
   before the neighbours), clamp `if (v >= plasma_levels) ... else if (v < 1)`, colour
   `v / 8 + 0xC0`, recursion tests `>= 2`, `int ym, xm` order (R1 tie). The product form of the
   random part does not matter (all forms compile the same). Left: the stack slots of the
   four parameters (original x1 8, y1 0Ch, y2 10h, x2 14h) and of the neighbour temporaries,
   and registers in the centre block. equiv.py 300 runs: equivalent (96% coverage). */
#include "../plasma.h"

void plasma_map_generate(int x1, int y1, int x2, int y2)
{
    int ym;
    int xm;
    int sum;
    int v;
    unsigned char *p;

    plasma_depth++;
    plasma_step = 0x140 >> plasma_depth;
    xm = (x1 + x2) >> 1;
    ym = (y1 + y2) >> 1;
    v = MAP(xm, y1);
    if (v == 0) {
        v = plasma_step * (((sub_06171c() & 0x7FFF) - 0x3FFF) * plasma_rough) >> 18;
        v += (MAP(x1, y1) + MAP(x2, y1) + 1) >> 1;
        if (v >= plasma_levels)
            v = plasma_levels - 1;
        else if (v < 1)
            v = 1;
        MAP(xm, y1) = v;
        *get_pixel_addr(xm, y1) = v / 8 + 0xC0;
    }
    sum = v;
    v = MAP(x2, ym);
    if (v == 0) {
        v = plasma_rough * ((sub_06171c() & 0x7FFF) - 0x3FFF) * plasma_step >> 18;
        v += (MAP(x2, y1) + MAP(x2, y2) + 1) >> 1;
        if (v >= plasma_levels)
            v = plasma_levels - 1;
        else if (v < 1)
            v = 1;
        MAP(x2, ym) = v;
        *get_pixel_addr(x2, ym) = v / 8 + 0xC0;
    }
    sum += v;
    v = MAP(xm, y2);
    if (v == 0) {
        v = plasma_step * (((sub_06171c() & 0x7FFF) - 0x3FFF) * plasma_rough) >> 18;
        v += (MAP(x1, y2) + MAP(x2, y2) + 1) >> 1;
        if (v >= plasma_levels)
            v = plasma_levels - 1;
        else if (v < 1)
            v = 1;
        MAP(xm, y2) = v;
        *get_pixel_addr(xm, y2) = v / 8 + 0xC0;
    }
    sum += v;
    v = MAP(x1, ym);
    if (v == 0) {
        v = plasma_rough * ((sub_06171c() & 0x7FFF) - 0x3FFF) * plasma_step >> 18;
        v += (MAP(x1, y1) + MAP(x1, y2) + 1) >> 1;
        if (v >= plasma_levels)
            v = plasma_levels - 1;
        else if (v < 1)
            v = 1;
        MAP(x1, ym) = v;
        *get_pixel_addr(x1, ym) = v / 8 + 0xC0;
    }
    sum += v;
    p = &MAP(xm, ym);
    if (*p == 0) {
        v = (sum + 2) >> 2;
        *p = v;
        *get_pixel_addr(xm, ym) = (unsigned short)v / 8 + 0xC0;
    }
    if (xm - x1 >= 2 || ym - y1 >= 2)
        plasma_map_generate(x1, y1, xm, ym);
    if (x2 - xm >= 2 || ym - y1 >= 2)
        plasma_map_generate(xm, y1, x2, ym);
    if (x2 - xm >= 2 || y2 - ym >= 2)
        plasma_map_generate(xm, ym, x2, y2);
    if (xm - x1 >= 2 || y2 - ym >= 2)
        plasma_map_generate(x1, ym, xm, y2);
    plasma_depth--;
}
