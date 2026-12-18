/* The GUI engine, SC3.EXE 0x23B60-0x23C8F: closing the topmost group (the screen under it
   restored, its widgets of every kind removed), a group by index, setting and testing its flags. */
#include "guigrp.h"

void gui_group_pop(void)
{
    int g;

    g = gui_group_depth - 1;
    draw_sprite_at(&gui_groups[g].save, gui_groups[g].x1, gui_groups[g].y1);
    sprite_free(&gui_groups[g].save);
    widget1_remove_n(ui_menu2_count - gui_groups[g].base[0]);
    widget2_remove_n(dat_0b3348 - gui_groups[g].base[1]);
    widget3_remove_n(dat_0b334c - gui_groups[g].base[2]);
    widget4_remove_n(dat_0b3350 - gui_groups[g].base[3]);
    widget5_remove_n(dat_0b3354 - gui_groups[g].base[4]);
    widget6_remove_n(dat_0b3358 - gui_groups[g].base[5]);
    memset(&gui_groups[g], 0, sizeof(struct gui_group));
    gui_group_depth--;
    clock_resume();
}

struct gui_group *gui_group_ptr(int g)
{
    if (g < 0 || g >= gui_group_depth)
        return 0;
    return &gui_groups[g];
}

void gui_group_set_flags(int g, unsigned short f, char on)
{
    if (g >= 0 && g < gui_group_depth) {
        if (on)
            gui_groups[g].flags |= f;
        else
            gui_groups[g].flags &= ~f;
    }
}

char gui_group_test_flag(int g, unsigned short f)
{
    return (gui_groups[g].flags & f) == f;
}
