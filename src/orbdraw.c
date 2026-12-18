/* The orbit view, SC3.EXE 0x1DED0-0x1DFDF: the planet surface (a plasma map with a 13x25 grid,
   or a picture for a visited planet), the lower panel. */
#include "orbdraw.h"

void orbit_draw_planet_surface(void)
{
    int i;
    short v;

    if (orbit_planet == -1 || planet_is_visited(orbit_planet))
        draw_sprite(get_cached_picture(0x2580003, 1));
    else {
        set_clip_rect_wh(0, 0xF0, 0x255, 0xF0);
        sub_061740(orbit_planet + current_system * 0xE1);
        draw_begin();
        plasma_map_init();
        set_color(0);
        for (i = 0; i < 13; i++) {
            v = i * 0xF0 / 13 + 0xF0;
            draw_line(0, v, 0x254, v);
        }
        for (i = 0; i < 25; i++) {
            v = i * 0x255 / 25;
            draw_line(v, 0, v, 0x1DF);
        }
        draw_end();
        reset_clip_rect();
    }
}

void orbit_draw_panel_bg(void)
{
    draw_sprite(orbit_panel_save);
}
