/* Colonies, SC3.EXE 0x2DC40-0x2DC6F: colony_can_host_object (nested: `if ((c = colony_find(p)))
   { if (...) return 1; return 0; } return 0;`). */
#include <stdlib.h>
#include <string.h>
#include "colony.h"
struct colony *colony_find(short planet);

int colony_can_host_object(short planet)
{
    struct colony *c;

    if ((c = colony_find(planet)) != 0) {
        if (c->side == 0 && c->level[9] > 0 && c->stored_object == (signed char)-1)
            return 1;
        return 0;
    }
    return 0;
}
