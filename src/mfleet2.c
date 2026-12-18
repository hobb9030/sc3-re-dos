/* The fleet editor of HyperMelee, SC3.EXE 0x38C70-0x38E7F: flashing a fleet slot, redrawing
   all slots, the scores of the two sides. */
#include "mfleet.h"

void fleet_slot_flash(unsigned short slot)
{
    unsigned short cls;
    int f;

    cls = melee_names[melee_edit_side][slot];
    f = 0xF;
    for (;;) {
        fleet_draw_ship_slot(1, f, cls, slot);
        delay_ticks(5);
        if (f == 0)
            break;
        if (f < 0x1D)
            f += 2;
        else
            f = 0;
    }
}

void fleet_slots_redraw_all(void)
{
    short i;
    short c;

    draw_begin();
    for (i = 0; i < 25; i++) {
        c = melee_names[melee_edit_side][i];
        if (c >= 0)
            fleet_draw_ship_slot(0, -1, c, i);
    }
    draw_end();
}

void fleet_draw_scores(void)
{
    char buf[20];

    load_font(2);
    set_text_outline_color(-1);
    set_text_colors(0xC, melee_edit_side != 0 ? 0 : 0x24);
    sprintf(buf, dat_0a9088, melee_score[0]);
    set_text_pos(0x27C - text_width(buf), 0x11E);
    set_color(melee_edit_side != 0 ? 0 : 0x24);
    fill_rect(2, 0x25A, 0x11D, 0x27B, 0x123);
    draw_text(buf);
    set_text_colors(10, melee_edit_side != 0 ? 0x24 : 0);
    sprintf(buf, dat_0a9088, melee_score[1]);
    set_text_pos(0x27C - text_width(buf), 0x12E);
    set_color(melee_edit_side != 0 ? 0x24 : 0);
    fill_rect(2, 0x25A, 0x12D, 0x27B, 0x133);
    draw_text(buf);
}
