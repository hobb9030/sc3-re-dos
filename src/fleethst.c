/* Fleets, SC3.EXE 0x2C3A0-0x2C3EF: is there a hostile fleet (side 2 or 9) in the current
   system. */
#include "fleet.h"

char fleet_hostile_present(void)
{
    int i;
    struct fleet *f;

    for (i = 0; i < fleet_count(); i++) {
        f = fleet_get(i);
        if (f && (f->side == (signed char)2 || f->side == (signed char)9) && f->system == current_system)
            return 1;
    }
    return 0;
}
