/* Battle view, drafts: melee_iso_project (0x405B0), melee_camera_iso_update (0x40FA0, matches).
   melee_camera_iso_update matched (rewrite round, 24.11) when written fresh: locals x, y, dx, dy
   in this order, the distances in the order dx then dy, and the magnitudes stored back into
   x and y (`x = abs(dx) >> 16;`), not into dx/dy.
   melee_iso_project: 68 lines differ (--exact). The core problem: the original loads z into ebp
   at entry and keeps rx (and the first product of rx) in memory [esp+4]/[esp]; ours gives ebp to
   rx and reads z from the stack. Order in the original: d = ry*cos + z*sin (ry*cos first), the
   tail computes ((rx+0x8000)>>16)*D, then h+0x8000, d>>16, rx quotient before the h quotient;
   ry is summed in esi and copied to ecx (looks like a variable reused).
   Tried (rewrite round, 24.11), all worse: fresh rewrite with that order (84-139); x/y/z params
   reused as dx/dy/h/d (z gets a register then, but `a` loses edi: 100-210); z = d (71); ry stored
   into dy (93-117); 1680 declaration orders of dx..q (none below 68); permute.py 8 rounds
   (552 -> 543, only (int) casts / statement moves). */
#include <stdlib.h>
#include "../mship.h"

extern char dat_0a9704[];               /* "grid" objects */
extern short dat_0c1980;                /* the 3D view is on */
extern int dat_0e9038, dat_0e903c;      /* the eye offset */
extern int dat_0e9040;                  /* the eye distance */
extern short dat_0e9044;                /* the zoom */
extern unsigned char dat_0e9046;        /* the pitch */
extern int dat_0c2214, dat_0c2218;      /* the point the camera looks at */

int sub_070820(char *a, char *b);       /* strcmp */
unsigned isqrt32(unsigned n);
void entity_set_color(struct mobj *o, unsigned char c);
void melee_object_free(struct mobj *o);
void melee_render_iso_scene(struct mobj *a, struct mobj *b, int x1, int y1, int x2, int y2);

/* the shortest difference on the wrapping arena */
#define WRAP(d) if ((d) < -0x13880000) (d) += 0x27100000; else if ((d) >= 0x13880000) (d) -= 0x27100000

void melee_iso_project(int cx, int cy, unsigned char angle, int x, int y, int z, short *sx, short *sy)
{
    int dx, dy, rx, ry, h, d, q;
    unsigned char a;

    dx = x - cx;
    dy = y - cy;
    WRAP(dx);
    WRAP(dy);
    a = 0xC0 - angle;
    rx = fixmul(dx, fcos(a)) - fixmul(dy, fsin(a));
    ry = fixmul(dx, fsin(a)) + fixmul(dy, fcos(a));
    h = fixmul(ry, fsin(dat_0e9046)) - fixmul(z, fcos(dat_0e9046));
    d = fixmul(z, fsin(dat_0e9046)) + fixmul(ry, fcos(dat_0e9046));
    d = (d + 0x8000) >> 16;
    rx = ((rx + 0x8000) >> 16) * dat_0e9040;
    h = (h + 0x8000) >> 16;
    q = dat_0e9040 - d;
    h = (dat_0e9040 * h - d * dat_0e903c) / q;
    rx = (rx - dat_0e9038 * d) / q;
    *sx = (rx * 310 + dat_0e9044 / 2) / dat_0e9044;
    *sy = (h * 310 + dat_0e9044 / 2) / dat_0e9044;
}
