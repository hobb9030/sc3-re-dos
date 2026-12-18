/* The planet surface, SC3.EXE 0x1E690-0x1E6DF: the 640x480 height map allocated and freed. */
#include "plasma.h"

void plasma_map_alloc(void)
{
    plasma_map = malloc(0x4B000);
    if (plasma_map)
        memset(plasma_map, 0, 0x4B000);
}

void plasma_map_free(void)
{
    if (plasma_map) {
        free(plasma_map);
        plasma_map = 0;
    }
}
