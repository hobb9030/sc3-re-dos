/* The GUI engine, SC3.EXE 0x23E10-0x23F5F: redrawing the topmost group; the events of the groups
   (Enter and Esc on the topmost one posted as events 0x2000 with 1 and 2, a click on a group
   remembered as the widget being pressed and, on its release, a click away from it posted as 1,
   a right button as 2). */
#include "guigrp.h"

#pragma pack(1)
struct point {
    short x, y;
};
struct ev {
    unsigned type;
    int key;                            /* +0x04 */
    int f8;
    struct point p;                     /* +0x0C */
};
#pragma pack()

extern int gui_pressed_index;                  /* the widget being pressed, -1 none */
extern signed char gui_pressed_kind;          /* its kind */

void sub_015ca0(int type, int key, int f8, struct point pos, int t);
int gui_group_hit_test(int x, int y);
char gui_group_handle_event(struct ev *e);

void gui_group_redraw(void)
{
    if (gui_group_depth != 0)
        gui_group_draw(gui_group_depth - 1);
}

char gui_group_handle_event(struct ev *e)
{
    int top;
    int n;

    if (gui_pressed_index == -1) {
        switch (e->type) {
        case 4:
            if (gui_group_depth != 0) {
                gui_pressed_index = gui_group_depth - 1;
                gui_pressed_kind = 0;
            }
            break;
        case 1:
            if (gui_group_depth > 0) {
                top = gui_group_depth - 1;
                if (e->key == 13)
                    sub_015ca0(0x2000, 1, top, e->p, 0);
                if (e->key == 27) {
                    sub_015ca0(0x2000, 2, top, e->p, 0);
                    return gui_group_depth;
                }
            }
            break;
        }
    } else {
        switch (e->type) {
        case 8:
            n = gui_group_hit_test(e->p.x, e->p.y);
            if (n != gui_pressed_index && e->key == 1)
                sub_015ca0(0x2000, 1, gui_pressed_index, e->p, 0);
            if (e->key == 2)
                sub_015ca0(0x2000, e->key, gui_pressed_index, e->p, 0);
            gui_pressed_kind = -1;
            gui_pressed_index = -1;
            break;
        }
    }
    return gui_group_depth;
}
