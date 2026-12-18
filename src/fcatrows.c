/* SC3.EXE 0x393A0-0x3950F: fleet_catalogue_draw_rows. */
#define set_draw_origin set_draw_origin_short
#include "mfleet.h"
#undef set_draw_origin
void set_draw_origin(int x, int y);  /* the original calls it without the prototype */

void fleet_catalogue_draw_rows(unsigned short top)
{
    char buf[60];
    unsigned short i, c;

    ui_tooltip_erase();
    set_clip_rect(0x259, 0x15, 0x27C, 0x109);
    load_font(2);
    set_text_outline_color(-1);
    set_text_colors(0xF, -1);
    for (i = 0; i < 7; i++) {
        if (i < melee_class_count)
            while (melee_class_info[c = (top + i) % 25].available == 0)
                top++;
        set_draw_origin(0x259, i * 0x23 + 0x14);
        draw_sprite(get_cached_picture(0x31, 1));
        if (i < melee_class_count) {
            set_draw_origin(0x25A, i * 0x23 + 0x15);
            draw_sprite(get_cached_picture(melee_class_info[c].icon, 1));
            sprintf(buf, dat_0a9088, melee_class_info[c].cost);
            set_text_pos(0x27C - text_width(buf), (i + 1) * 0x23 + 0x15 - cursor_h - 1);
            draw_text(buf);
        }
    }
    reset_clip_rect();
    set_draw_origin(0, 0);
    ui_tooltip_set_hover();
}
