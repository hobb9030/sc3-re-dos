/* The orbit view, SC3.EXE 0x1B340-0x1B48F: redraw, open (lists, widgets, surface, the saved
   lower panel) and close. */
#include "orbview.h"

void orbit_view_redraw(void)
{
    draw_begin();
    draw_sprite(get_cached_picture(0x2580002, 1));
    draw_sprite_at(&orbit_panel_save, 0, 0xF0);
    orbit_draw_resource_counters();
    orbit_draw_crew_counters();
    orbit_draw_ship_counters();
    gui_draw_all();
    orbit_draw_colony_dig();
    draw_end();
}

void orbit_view_close(void)
{
    plasma_map_free();
    orbit_view_free_panel();
    gui_shutdown();
    if (orbit_text_ctx != -1) {
        pop_text_context(orbit_text_ctx);
        orbit_text_ctx = -1;
    }
}

void orbit_view_free_panel(void)
{
    sprite_free(&orbit_panel_save);
}

void orbit_view_open(void)
{
    orbit_selected = -1;
    orbit_cargo_scroll = 0;
    set_color(0);
    fill_rect(2, 0, 0xF0, 0x255, 0x1E0);
    orbit_view_build_lists();
    orbit_view_build_widgets();
    orbit_view_scroll_cargo();
    plasma_map_alloc();
    plasma_map_build_palette();
    orbit_draw_planet_surface();
    orbit_panel_save = sprite_init();
    capture_rect(&orbit_panel_save, 0, 0xF0, 0x255, 0x1E0);
    orbit_view_redraw();
    orbit_draw_planet_tooltip();
}
