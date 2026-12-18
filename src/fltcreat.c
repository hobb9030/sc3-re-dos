/* SC3.EXE 0x2BC30-0x2BD3F: fleet_create. */
#include <stdlib.h>
#include <string.h>
#include "fleet.h"

/* The original tests and sets these flags through 16-bit bit-fields (`test byte ptr [m], imm`
   with ecx left free for the loop limit: the 8-bit bit-fields of fleet.h make wcc386 keep a
   byte register free and push the temporaries into esi/edi); fleet_update_all and fleet_meet
   (matched) use the 8-bit ones. */
union fleet_flags16 {
    unsigned short w;
    struct {
        unsigned short b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1;
        unsigned short orbiting : 1;    /* 0x0020 */
        unsigned short moving : 1;      /* 0x0040 */
        unsigned short at_planet : 1;   /* 0x0080 */
        unsigned short h0 : 7;
        unsigned short used : 1;        /* 0x8000 */
    } b;
};
#define FLAGS16(f) (((union fleet_flags16 *)&(f).flags)->b)

int fleet_create(short planet, signed char side)
{
    int i;
    struct fleet *f;
    struct fleet_planet *p;

    for (i = 0; i < fleet_max; i++)
        if (!FLAGS16(fleet_array[i]).used)
            break;
    if (i >= fleet_max) {
        fleet_max += 32;
        fleet_array = realloc(fleet_array, fleet_max * sizeof(struct fleet));
        memset(&fleet_array[fleet_max - 32], 0, 32 * sizeof(struct fleet));
    }
    f = &fleet_array[i];
    memset(f, 0, sizeof(struct fleet));
    f->system = planet_get_system(planet);
    f->target = -1;
    f->planet = planet;
    f->flags.w |= 0x8080;
    p = planet_get(planet);
    if (p) {
        f->x = p->gx << 16;
        f->y = p->gy << 16;
    } else {
        f->x = 0;
        f->y = 0;
    }
    f->side = side;
    return i;
}
