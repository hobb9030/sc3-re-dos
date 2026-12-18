/* SC3.EXE 0x1DFE0-0x1E13F: orbit_draw_colony_dig. */
#include "orbdraw.h"

void orbit_draw_colony_dig(void)
{
    char buf[12];
    struct colony *c;
    struct dig *ds;
    struct widget2 *w;
    int y, x2, yy;

    c = colony_find(orbit_planet);
    ds = (struct dig *)digsite_get(digsite_find_by_planet(orbit_planet));
    draw_begin();
    if (c != 0)
        widget2_draw_one(0x44);
    if (ds != 0 && !(ds->flags & 1)) {
        if (ds->flags & 2) {
            widget2_draw_one(0x45);
            w = widget2_ptr_checked(0x45);
            x2 = w->x2;
            y = w->y2;
            load_font(2);
            set_text_colors(0xF, -1);
            y--;
            sprintf(buf, dat_0a613c, ds->done * 100 / ds->total);
            yy = y - cursor_h;
            x2--;
            x2 -= text_width(buf);
            set_text_pos(x2, yy + 1);
            draw_text(buf);
        } else
            draw_sprite_at(get_cached_picture(0xC8015A, 1), ds->x - 0x11, ds->y - 0x11);
    }
    if (orbit_marker_x != 0 || orbit_marker_y != 0)
        draw_sprite_at(get_cached_picture(0xC8015B, 1), orbit_marker_x - 0x11, orbit_marker_y - 0x11);
    draw_end();
}
