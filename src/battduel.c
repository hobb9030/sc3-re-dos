/* SC3.EXE 0x2CDA0-0x2CEAF: battle_duel_round. */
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

char battle_duel_round(struct ship *a, struct ship *b)
{
    int dmg;
    short crew[2];
    int power[2];
    int i;

    crew[0] = a->crew;
    crew[1] = b->crew;
    power[0] = battle_matrix[a->type][b->type] > (unsigned char)10 ? battle_matrix[a->type][b->type] : 10;
    power[1] = battle_matrix[b->type][a->type] > (unsigned char)10 ? battle_matrix[b->type][a->type] : 10;
    i = sub_06171c() % 2;
    while (crew[i]) {
        dmg = (sub_06171c() % 100 * 10 * power[i] + 5000) / 10000;
        i ^= 1;
        crew[i] -= dmg < crew[i] ? dmg : crew[i];
    }
    a->crew = crew[0];
    b->crew = crew[1];
    return crew[1] > crew[0];
}
