/* GUI widgets of kind 3 (sliders), SC3.EXE 0x26470-0x2664F: the mouse over a slider, pressing and
   dragging its thumb (every move posts an event 0x2000, the release ends the drag). */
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
extern signed char dat_0b3334;          /* the kind of the widget under the mouse */
extern int dat_0b3338, dat_0b333c;      /* the widget under the mouse, since when */

int get_ticks(void);
int widget3_hit_test(short x, short y);
char widget3_test_flags(int n, unsigned short f);
void widget3_drag_update(int n, struct point p);
void widget3_draw_one(int n);
void sub_015ca0(int type, int key, int f8, struct point pos, int t);

char widget3_handle_event(struct ev *e)
{
    int n;

    if (gui_pressed_index == -1) {
        switch (e->type) {
        case 4:
            dat_0b3334 = -1;
            dat_0b3338 = -1;
            dat_0b333c = 0;
            if (e->key == 1) {
                n = widget3_hit_test(e->p.x, e->p.y);
                if (n != -1 && !widget3_test_flags(n, 2)) {
                    gui_pressed_index = n;
                    gui_pressed_kind = 3;
                }
                if (gui_pressed_index != -1) {
                    widget3_drag_update(gui_pressed_index, e->p);
                    widget3_draw_one(gui_pressed_index);
                    sub_015ca0(0x2000, 5, gui_pressed_index, e->p, 0);
                    return 1;
                }
            }
            break;
        case 2:
            n = widget3_hit_test(e->p.x, e->p.y);
            if (n == -1) {
                if (dat_0b3334 == (signed char)3) {
                    dat_0b3338 = n;
                    dat_0b3334 = -1;
                    dat_0b333c = get_ticks();
                }
            } else if (n != dat_0b3338 || dat_0b3334 != (signed char)3) {
                dat_0b3338 = n;
                dat_0b3334 = 3;
                dat_0b333c = get_ticks();
                return 0;
            }
            break;
        }
    } else
        switch (e->type) {
        case 8:
            widget3_drag_update(gui_pressed_index, e->p);
            widget3_draw_one(gui_pressed_index);
            sub_015ca0(0x2000, 5, gui_pressed_index, e->p, 0);
            gui_pressed_kind = -1;
            gui_pressed_index = -1;
            return 1;
        case 2:
            widget3_drag_update(gui_pressed_index, e->p);
            widget3_draw_one(gui_pressed_index);
            sub_015ca0(0x2000, 5, gui_pressed_index, e->p, 0);
            return 1;
        }
    return 0;
}
