/* The planet surface, SC3.EXE 0x1E870-0x1E8FF: the temperature at a point of the height map. */
#include "plasma.h"

int plasma_map_sample(struct point pt)
{
    int r, v;

    if (plasma_map == 0)
        return planet_get_min_y();
    r = planet_get_max_z() - planet_get_min_y();
    v = MAP(pt.x, pt.y) * r / 256;
    return (planet_get_max_z() - v) * (plasma_temp_max - plasma_temp_min) / 256 + plasma_temp_min;
}
