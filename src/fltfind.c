/* SC3.EXE 0x2C280-0x2C39F: fleet_find_orbiting, fleet_find_next_by_planet,
   fleet_find_next_docked. */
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

int fleet_find_orbiting(short planet)
{
    int i;

    for (i = 0; i < fleet_max; i++)
        if (planet == fleet_array[i].planet && FLAGS16(fleet_array[i]).orbiting)
            return i;
    return -1;
}

int fleet_find_next_by_planet(short planet, int i)
{
    for (i++; i < fleet_max; i++)
        if (FLAGS16(fleet_array[i]).used && FLAGS16(fleet_array[i]).at_planet && fleet_array[i].planet == planet)
            return i;
    return -1;
}

int fleet_find_next_docked(short planet, int i)
{
    struct fleet *f;

    for (i++; i < fleet_max; i++) {
        f = &fleet_array[i];
        if (FLAGS16(*f).used && FLAGS16(*f).at_planet && planet == f->planet && !FLAGS16(*f).orbiting)
            return i;
    }
    return -1;
}
