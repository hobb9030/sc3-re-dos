/* The battle scene, SC3.EXE 0x3F000-0x3F18F: melee_camera_center_on_ships - the centre of the
   view is the middle of the two ships (with one ship the last known position of the other);
   ships more than 5000 units apart are nearer across the edge of the arena (it wraps at 10000).
   The distances on both axes go to *dx and *dy unless the 3D view is on. The wrap-around
   choice is if/else with a coord_wrap_x/_y call in each branch. */
#include <stdlib.h>
#include "mship.h"

extern int dat_0c2208, dat_0c220c;  /* the last position of the second ship */
extern short dat_0c1988, dat_0c198a; /* the centre of the view */
extern short dat_0c197c;            /* the 3D view is on */

int coord_wrap_x(int x);
int coord_wrap_y(int y);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int fixdiv(int a, int b);
#pragma aux fixdiv = "xor eax,eax" "shrd eax,edx,16" "sar edx,16" "idiv ebx" parm [edx] [ebx] value [eax] modify [edx];

void melee_camera_center_on_ships(struct mobj *a, struct mobj *b, int *dx, int *dy)
{
    int ay;
    int ax;
    int cy;
    int cx;
    int ddy;
    int ddx;

    if (a) {
        ax = dat_0c2208 = a->old.x;
        ay = dat_0c220c = a->old.y;
    }
    if (b) {
        dat_0c2208 = b->old.x;
        dat_0c220c = b->old.y;
    }
    if (!a) {
        ax = dat_0c2208;
        ay = dat_0c220c;
    }
    cx = fixdiv(dat_0c2208 + ax, 0x20000);
    cy = fixdiv(dat_0c220c + ay, 0x20000);
    ddx = abs(dat_0c2208 - ax);
    ddy = abs(dat_0c220c - ay);
    if (ddx > 0x13880000) {
        ddx = abs(coord_delta_wrap_x(ddx));
        if (ax < dat_0c2208)
            cx = coord_wrap_x(fixdiv(ddx, 0x20000) + dat_0c2208);
        else
            cx = coord_wrap_x(fixdiv(ddx, 0x20000) + ax);
    }
    if (ddy > 0x13880000) {
        ddy = abs(coord_delta_wrap_y(ddy));
        if (ay < dat_0c220c)
            cy = coord_wrap_y(fixdiv(ddy, 0x20000) + dat_0c220c);
        else
            cy = coord_wrap_y(fixdiv(ddy, 0x20000) + ay);
    }
    if (!dat_0c197c) {
        *dx = ddx;
        *dy = ddy;
    }
    dat_0c1988 = cx >> 16;
    dat_0c198a = cy >> 16;
}
