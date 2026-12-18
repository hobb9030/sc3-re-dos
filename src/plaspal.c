/* SC3.EXE 0x1E6E0-0x1E86F: plasma_map_build_palette. */
#include "plasma.h"

void plasma_map_build_palette(void)
{
    unsigned char pal[768];
    struct planet *p;
    int range, span, base, i, j, k;

    p = planet_get(orbit_planet);
    if (p != 0 && !planet_is_visited(orbit_planet)) {
        read_picture_header(0x2580001);
        memcpy(pal, palette_lut, 768);
        read_picture_header(0x2580000);
        plasma_temp_min = p->temp_min;
        plasma_temp_max = p->temp_max;
        span = plasma_temp_max - plasma_temp_min;
        range = planet_get_max_z() - planet_get_min_y();
        if (range == 0)
            range++;
        base = (plasma_temp_max - planet_get_min_y()) * 255 / range;
        for (j = 0x240, i = 0; j != 0x2A0; j += 3, i++) {
            k = (base - i * (span * 8) / range) * 3;
            palette_lut[j] = pal[k];
            palette_lut[j + 1] = pal[k + 1];
            palette_lut[j + 2] = pal[k + 2];
        }
        palette_lut[0x21C] = 0x3F;
        palette_lut[0x21D] = 0;
        palette_lut[0x21E] = 0;
        palette_lut[0x21F] = 0x10;
        palette_lut[0x220] = 0;
        palette_lut[0x221] = 0;
        palette_lut[0x216] = 0x3F;
        palette_lut[0x217] = 0x3F;
        palette_lut[0x218] = 0;
        palette_lut[0x219] = 0x10;
        palette_lut[0x21A] = 0x10;
        palette_lut[0x21B] = 0;
        palette_lut[0x210] = 0;
        palette_lut[0x211] = 0x3F;
        palette_lut[0x212] = 0;
        palette_lut[0x213] = 0;
        palette_lut[0x214] = 0x10;
        palette_lut[0x215] = 0;
        return;
    }
    read_picture_header(0x2580000);
}
