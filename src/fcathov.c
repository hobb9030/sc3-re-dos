/* SC3.EXE 0x389C0-0x38B3F: fleet_catalogue_draw_hover_row. */
#define set_draw_origin set_draw_origin_short
#include "mfleet.h"
#undef set_draw_origin
void set_draw_origin(int x, int y);  /* the original calls it without the prototype */

void fleet_catalogue_draw_hover_row(short n)
{
    char buf[60];
    unsigned short row, i, k, c;

    draw_begin();
    k = 0;
    row = n - (ui_button_count - melee_catalogue_buttons - 6);
    for (i = 0; i <= row; i++) {
        while (melee_class_info[c = (melee_catalogue_top[melee_edit_side] + k) % 25].available == 0)
            k++;
        k++;
    }
    ui_tooltip_erase();
    set_draw_origin(0x259, row * 0x23 + 0x14);
    draw_sprite(get_cached_picture(0x31, 1));
    if (row < melee_class_count) {
        set_draw_origin(0x25A, row * 0x23 + 0x15);
        draw_sprite(get_cached_picture(melee_class_info[c].icon, 1));
        load_font(2);
        set_text_outline_color(-1);
        set_text_colors(0xF, -1);
        sprintf(buf, dat_0a9088, melee_class_info[c].cost);
        set_text_pos(0x27C - text_width(buf), (row + 1) * 0x23 + 0x15 - cursor_h - 1);
        draw_text(buf);
    }
    set_draw_origin(0, 0);
    ui_tooltip_set_hover();
    draw_end();
}
