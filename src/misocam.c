/* Battle view, SC3.EXE 0x40FA0-0x4109F: melee_camera_iso_update - the camera of the 3D view
   (locals x, y, dx, dy in this order, the magnitudes stored back into x and y). */
#include <stdlib.h>
#include "mship.h"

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

void melee_camera_iso_update(struct mobj *a, struct mobj *b)
{
    int x;
    int y;
    int dx;
    int dy;

    if (a) {
        x = dat_0c2214 = a->old.x;
        y = dat_0c2218 = a->old.y;
    }
    if (b) {
        dat_0c2214 = b->old.x;
        dat_0c2218 = b->old.y;
    }
    if (!a) {
        x = dat_0c2214;
        y = dat_0c2218;
    }
    dx = dat_0c2214 - x;
    dy = dat_0c2218 - y;
    WRAP(dx);
    WRAP(dy);
    x = abs(dx) >> 16;
    y = abs(dy) >> 16;
    dat_0e9044 = isqrt32(x * x + y * y);
    if (dat_0e9044 > 3000)
        dat_0e9044 = 3000;
    else if (dat_0e9044 < 700)
        dat_0e9044 = 700;
    melee_render_iso_scene(a, b, 0x13F, 0xFC, 0x18, 0x1DF);
}
