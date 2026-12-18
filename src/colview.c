/* The colony view, SC3.EXE 0x184E0-0x186EF: the counters (population, raw, material, progress)
   and the numbers of the seven sliders. */
#include "colview.h"

void colony_draw_counters(void)
{
    struct widget2 *w;
    int y;
    int x;
    int i;

    for (i = 0; i < 7; i++) {
        w = widget2_ptr_checked(i);
        x = w->x2;
        y = w->y2 - 6;
        load_font(2);
        set_text_pos(x, y);
        set_text_colors(0xF, -1);
        set_text_outline_color(-1);
        if (i == 0)
            sub_015b60(colony_view_colony->pop, x, y);
        else if (i == 2)
            sub_015b60(colony_view_colony->material, x, y);
        else if (i == 1)
            sub_015b60(colony_view_colony->raw, x, y);
        else {
            if (i == 3 && colony_view_colony->building != -1) {
                x -= text_width(dat_0a5f18);
                sub_015b60(colony_view_colony->progress_build / 1000, x, y);
                draw_text(dat_0a5f18);
            } else if (i == 4) {
                x -= text_width(dat_0a5f18);
                sub_015b60(colony_view_colony->progress_ship / 1000, x, y);
                draw_text(dat_0a5f18);
            } else if (i == 5 && colony_view_colony->stored_object != 0) {
                x -= text_width(dat_0a5f18);
                sub_015b60(colony_view_colony->progress_store / 1000, x, y);
                draw_text(dat_0a5f18);
            }
        }
    }
}

void colony_update_facility_numbers(char capture)
{
    int points[12];
    int x;
    struct slider *w;
    struct sprite *s;
    int y;
    int i;

    s = colony_number_saves;
    colony_apportion_points(colony_view_colony, points);
    for (i = 0; i < 7; i++) {
        w = slider_ptr(i);
        x = w->x2;
        y = w->y - 10;
        set_draw_origin(0, 0);
        if (capture) {
            sprite_free(s);
            capture_rect(s, x, y, x + 0x12, y + 8);
        }
        draw_sprite(s);
        load_font(2);
        set_text_pos(x, y);
        set_text_colors(0xF, -1);
        set_text_outline_color(-1);
        sub_015b40(points[colony_slider_actions[i]]);
        s++;
    }
}
