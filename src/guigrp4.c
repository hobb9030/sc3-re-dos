/* The GUI engine, SC3.EXE 0x241F0-0x2425F: gui_group_hit_test - the first open group (from the
   bottom of the stack) that contains a point and is not hidden (flag 1), or -1. */
#include "guigrp.h"

int gui_group_hit_test(int x, int y);

int gui_group_hit_test(int x, int y)
{
    int i;

    for (i = 0; i < gui_group_depth; i++) {
        if (x >= gui_groups[i].x1 && x < gui_groups[i].x2 && y >= gui_groups[i].y1
            && y < gui_groups[i].y2 && !gui_group_test_flag(i, 1))
            return i;
    }
    return -1;
}
