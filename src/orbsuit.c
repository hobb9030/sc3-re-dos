/* SC3.EXE 0x1DD20-0x1DECF: orbit_update_suitability. */
#include "orbdraw.h"

void orbit_update_suitability(struct point p)
{
    short i;
    signed char r;
    int v;
    signed char id;

    if (orbit_planet != -1 && p.x >= 0 && p.x < 0x255 && p.y >= 0xF0 && p.y < 0x1E0) {
        if (orbit_suit_point.x != p.x || orbit_suit_point.y != p.y) {
            draw_begin();
            for (i = 0; i < 17; i++) {
                id = orbit_crew_items[i];
                r = res_of_object(id);
                if (r != (signed char)-1) {
                    v = race_planet_suitability(r, orbit_planet, plasma_map_sample(p));
                    if (v <= 0x21) {
                        bar_set_color_full(i, 0xB4);
                        bar_set_color_empty(i, 0xB5);
                    } else if (v <= 0x43) {
                        bar_set_color_full(i, 0xB2);
                        bar_set_color_empty(i, 0xB3);
                    } else {
                        bar_set_color_full(i, 0xB0);
                        bar_set_color_empty(i, 0xB1);
                    }
                    bar_set_value(i, v > 1 ? v : 1);
                } else
                    bar_set_value(i, 0);
            }
            draw_end();
        }
    } else {
        gui_set_draw_enabled(0);
        if (orbit_suit_point.x != p.x || orbit_suit_point.y != p.y)
            for (i = 0; i < 17; i++) {
                bar_set_value(i, 0);
                bar_set_color_full(i, 0);
                bar_set_color_empty(i, 0);
            }
        gui_set_draw_enabled(1);
        widget4_draw_all();
    }
    orbit_suit_point = p;
}
