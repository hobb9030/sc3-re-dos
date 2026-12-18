/* Fleets, SC3.EXE 0x2C1D0-0x2C1EF: fleet_get_side, fleet_no_side. fleet_get_side ends in a
   conditional tail call of fleet_no_side (`return -1`, the aligned block at 0x2C1E0 that Ghidra
   counts as part of fleet_get_side). */
#include <stdlib.h>
#include <string.h>
#include "fleet.h"

int fleet_no_side(void);

int fleet_get_side(int n)
{
    struct fleet *f;

    f = fleet_get(n);
    if (f)
        return f->side;
    return fleet_no_side();
}

int fleet_no_side(void)
{
    return -1;
}
