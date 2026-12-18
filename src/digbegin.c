/* Dig sites, SC3.EXE 0x280A0-0x280DF: digsite_begin. The begun bit is set before `progress = 0`:
   the flags byte is then read once into dl, copied to dh and or'ed, as in the original. */
#include "digsite.h"

void digsite_begin(short n)
{
    struct digsite *p;

    p = digsite_get(n);
    if (p && !p->flags.b.begun) {
        p->flags.b.begun = 1;
        p->progress = 0;
        planet_set_flag(p->planet, 0x20, 1);
    }
}
