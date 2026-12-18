/* The orbit view, SC3.EXE 0x1E140-0x1E1DF: the tooltip of the planet, the overlay redrawn when
   the marker under the mouse goes away. */
#include "orbdraw.h"

void orbit_draw_planet_tooltip(void)
{
    if (orbit_planet >= 0 && !planet_is_visited(orbit_planet)) {
        draw_begin();
        text_context_activate(orbit_text_ctx);
        system_view_draw_planet_tooltip(9, 0xB8, orbit_planet);
        draw_end();
    }
}

void orbit_redraw_overlay(void)
{
    struct point p;

    p = orbit_code_static;
    if (orbit_marker_x != 0 || orbit_marker_y != 0) {
        orbit_marker_x = 0;
        orbit_marker_y = 0;
        draw_begin();
        orbit_update_suitability(p);
        orbit_draw_panel_bg();
        orbit_draw_colony_dig();
        draw_end();
    }
}
