/* SC3.EXE 0x280E0-0x2810F: digsite_special_reset. */
#include "digsite.h"

void digsite_special_reset(void)
{
    struct digsite *p;

    p = digsite_get(digsite_find_by_planet(0x156));
    if (p) {
        p->object = 0x41;
        p->needed = 1;
        p->flags.w = 0;
    }
}
