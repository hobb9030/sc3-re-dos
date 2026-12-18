/* Planets, SC3.EXE 0x2B530-0x2B5BF: planet_compute_bounds (the counter is `unsigned i`, as in
   queue2.c: the join label after `?:` is then aligned as in the original). */
#include "planet.h"

void planet_compute_bounds(void)
{
    unsigned i;

    planet_max_x = 0;
    planet_min_y = 0;
    planet_max_z = 0;
    for (i = 0; i < 1028; i++) {
        planet_max_x = planet_table[i].x > planet_max_x ? planet_table[i].x : planet_max_x;
        planet_min_y = planet_table[i].y < planet_min_y ? planet_table[i].y : planet_min_y;
        planet_max_z = planet_table[i].z > planet_max_z ? planet_table[i].z : planet_max_z;
    }
}
