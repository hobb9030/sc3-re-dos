/* Battle view, SC3.EXE 0x40480-0x405AF: melee_grid_init, melee_view_reset, melee_grid_clear,
   melee_grid_clear_checked. */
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

void melee_grid_init(void)
{
    struct mobj *o;
    short i;

    for (i = 0; i < 256; i++) {
        o = melee_object_new(dat_0a9704);
        melee_object_append(o);
        o->old.x = i / 16 * 0x2710000;
        o->old.y = i % 16 * 0x2710000;
        o->flags = 0x2048;
        o->life = 1;
        entity_set_class(o, 1);
        entity_set_color(o, 7);
    }
}

void melee_view_reset(void)
{
    if (dat_0c1980)
        melee_grid_init();
    dat_0e9044 = 3000;
    dat_0e9046 = 0xE;
    dat_0e9038 = 0;
    dat_0e903c = 0;
    dat_0e9040 = 0x2800;
}

void melee_grid_clear(void)
{
    struct mobj *e, *next;

    for (e = melee_object_first(); e; e = next) {
        next = e ? e->next : 0;
        if (!sub_070820(e->name, dat_0a9704))
            melee_object_free(e);
    }
}

void melee_grid_clear_checked(void)
{
    if (dat_0c1980)
        melee_grid_clear();
}
