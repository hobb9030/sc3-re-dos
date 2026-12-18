/* Fleets, SC3.EXE 0x2BF30-0x2BF3F: speed on the galaxy map (the flagship, fleet 0, is
   faster). */
#include "fleet.h"

int fleet_get_speed(int n)
{
    if (n == 0)
        return 0x3C00000;
    return 0x2800000;
}
