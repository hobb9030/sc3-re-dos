/* The orbit view, SC3.EXE 0x1E610-0x1E68F: the number shown on a slot, two hooks and an
   empty function. */
#include "orbdraw.h"

unsigned orbit_object_count(int fleet, int o)
{
    int f;
    struct object *obj;

    f = fleet_find_orbiting(orbit_planet);
    obj = object_get(o);
    if (fleet == 0 && (signed char)o != (signed char)0x1E)
        return obj->pic + 3;
    if (fleet == f && f != -1)
        return obj->pic + 1;
    return obj->pic;
}

void sub_01e660(int v)
{
    orbit_hook_a = v;
}

void sub_01e670(int v)
{
    orbit_hook_b = v;
}

void sub_01e680(void)
{
}
