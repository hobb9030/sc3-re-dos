/* Encounters, SC3.EXE 0x2C5E0-0x2C69F: the fleet that the flagship meets (-1 none) and
   whether the other fleet came to it. */
#include "fleet.h"

void encounter_mark(int a, int b)
{
    encounter_fleet = -1;
    if (b == 0) {
        encounter_fleet = a;
        encounter_flag = 1;
        return;
    }
    encounter_flag = 0;
    if (a == 0)
        encounter_fleet = b;
}

void encounter_clear(void)
{
    encounter_flag = 0;
    encounter_fleet = -1;
}

char encounter_is_none(void)
{
    return encounter_fleet == -1;
}

char encounter_is_active(void)
{
    return encounter_fleet != -1;
}

int encounter_get_fleet(void)
{
    return encounter_fleet;
}

char encounter_get_flag(void)
{
    return encounter_flag;
}

char encounter_is_pending(void)
{
    if (!encounter_get_flag() && encounter_is_active())
        return 1;
    return 0;
}
