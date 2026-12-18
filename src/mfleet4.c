/* The fleet editor of HyperMelee, SC3.EXE 0x3A180-0x3A27F: redrawing the fleet screen. */
#include "mfleet.h"

void melee_fleet_screen_redraw(void)
{
    int i;

    draw_begin();
    clear_screen(0);
    melee_draw_starfield(0x19);
    draw_picture_id(4);
    if (melee_class_count > 7) {
        draw_picture_id(7);
        draw_picture_id(8);
    }
    for (i = ui_button_count - melee_catalogue_buttons + 1; i <= ui_button_count; i++)
        ui_widget_draw(i, i == ui_button_count ? 0xC : 0x1E);
    if (!ui_button_bar[ui_button_count - 2].enabled) {
        push_draw_origin(ui_button_bar[ui_button_count - 2].x + 1, ui_button_bar[ui_button_count - 2].y + 1);
        draw_picture_id(0x2C);
        pop_draw_origin();
    }
    fleet_slots_redraw_all();
    fleet_catalogue_draw_rows(melee_catalogue_top[melee_edit_side]);
    fleet_draw_scores();
    draw_end();
}
