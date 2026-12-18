/* SC3.EXE 0x23C90-0x23E0F: gui_group_set_title, gui_group_array_base, gui_group_array_count. */
#include "guigrp.h"

void gui_group_set_title(int g, char *title)
{
    if (g >= 0 && g < gui_group_depth)
        gui_groups[g].title = title;
}

int gui_group_array_base(int g, char kind)
{
    switch (kind) {
    case 1:
        return gui_groups[g].base[0];
    case 2:
        return gui_groups[g].base[1];
    case 3:
        return gui_groups[g].base[2];
    case 4:
        return gui_groups[g].base[3];
    case 5:
        return gui_groups[g].base[4];
    case 6:
        return gui_groups[g].base[5];
    }
    return 0;
}

int gui_group_array_count(int g, char kind)
{
    int n;

    n = 0;
    switch (kind) {
    case 1:
        if (g == gui_group_depth - 1)
            n = ui_menu2_count - gui_groups[g].base[0];
        else
            n = gui_groups[g + 1].base[0] - gui_groups[g].base[0];
        break;
    case 2:
        if (g == gui_group_depth - 1)
            n = dat_0b3348 - gui_groups[g].base[1];
        else
            n = gui_groups[g + 1].base[1] - gui_groups[g].base[1];
        break;
    case 3:
        if (g == gui_group_depth - 1)
            n = dat_0b334c - gui_groups[g].base[2];
        else
            n = gui_groups[g + 1].base[2] - gui_groups[g].base[2];
        break;
    case 4:
        if (g == gui_group_depth - 1)
            n = dat_0b3350 - gui_groups[g].base[3];
        else
            n = gui_groups[g + 1].base[3] - gui_groups[g].base[3];
        break;
    case 5:
        if (g == gui_group_depth - 1)
            n = dat_0b3354 - gui_groups[g].base[4];
        else
            n = gui_groups[g + 1].base[4] - gui_groups[g].base[4];
        break;
    }
    return n;
}
