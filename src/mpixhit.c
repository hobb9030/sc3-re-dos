/* Battle collisions, SC3.EXE 0x400A0-0x4031F: melee_ray_hit_test - a ray from (x0, y0) to
   (x1, y1) walked over the sprite s (its top left corner at bx, by) with Bresenham's steps; the
   first opaque pixel (colour 0xFF is transparent) is the point hit. World coordinates are 16.16;
   a sprite pixel is 0x2BDC1 world units (2.74), so a world length times 0x5D63 is pixels. */
#include <stdlib.h>
#include <string.h>
#include "mship.h"
#include "surface.h"

extern unsigned char dat_0e6070[];  /* scratch: the pixels of the first sprite */

int melee_ray_hit_test(int x0, int y0, int x1, int y1, int bx, int by, struct surface *sp, struct hitpt *at)
{
    int dy;
    int dx2;
    int dy2;
    int dx;
    int err;
    int n;
    short px;
    short py;
    short sx;
    short sy;
    unsigned char *p;

    dx = (short)(fixmul(abs(x1 - x0), 0x5D63) >> 16);
    dy = (short)(fixmul(abs(y1 - y0), 0x5D63) >> 16);
    if (dx < 1 && dy < 1)
        return 0;
    px = fixmul(x0 - bx, 0x5D63) >> 16;
    if (px < 0)
        px = 0;
    py = fixmul(y0 - by, 0x5D63) >> 16;
    if (py < 0)
        py = 0;
    p = *sp->pixels + px + py * sp->w;
    sx = x1 - x0 >= 0 ? 1 : -1;
    sy = y1 - y0 >= 0 ? 1 : -1;
    dx2 = dx * 2;
    dy2 = dy * 2;
    if (dx >= dy) {
        err = dy2 - dx;
        for (n = 0; n <= dx; n++) {
            if (*p != 0xFF) {
                at->x = x0;
                at->y = y0;
                return 1;
            }
            while (err >= 0) {
                y0 += fixmul(sy << 16, 0x2BDC1);
                p += sy * sp->w;
                err -= dx2;
            }
            x0 += fixmul(sx << 16, 0x2BDC1);
            p += sx;
            err += dy2;
        }
    } else {
        err = dx2 - dy;
        for (n = 0; n <= dy; n++) {
            if (*p != 0xFF) {
                at->x = x0;
                at->y = y0;
                return 1;
            }
            while (err >= 0) {
                x0 += fixmul(sx << 16, 0x2BDC1);
                p += sx;
                err -= dy2;
            }
            y0 += fixmul(sy << 16, 0x2BDC1);
            p += sy * sp->w;
            err += dx2;
        }
    }
    return 0;
}
