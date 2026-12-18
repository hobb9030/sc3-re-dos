/* GUI widgets of kind 2 (hot rectangles with a picture), SC3.EXE 0x25D40-0x2600F: the mouse over
   them, pressing one (highlighted while the button is held and the mouse stays on it) and the
   release, posted as an event 0x2000 at the centre of the widget. */
#pragma pack(1)
struct point {
    short x, y;
};
struct widget2 {                        /* 0x1E bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    unsigned short flags;               /* +0x10 */
    char *tip;                          /* +0x12 */
    unsigned pic;                       /* +0x16 */
    void *sprite;                       /* +0x1A */
};
struct ev {
    unsigned type;
    int key;                            /* +0x04 */
    int f8;
    struct point p;                     /* +0x0C */
};
#pragma pack()

extern struct widget2 dat_0e47b0[100];
extern int gui_pressed_index;                  /* the widget being pressed, -1 none */
extern signed char gui_pressed_kind;          /* its kind */
extern signed char dat_0b3334;          /* the kind of the widget under the mouse */
extern int dat_0b3338, dat_0b333c;      /* the widget under the mouse, since when */

int get_ticks(void);
int widget2_hit_test(short x, short y);
char widget2_test_flags(int n, unsigned short f);
void widget2_set_flags(int n, unsigned short f, char on);
void widget2_draw_one(int n);
void sub_015ca0(int type, int key, int f8, struct point pos, int t);

char widget2_handle_event(struct ev *e)
{
    int n;
    struct point p;

    if (gui_pressed_index == -1) {
        switch (e->type) {
        case 4:
            dat_0b3334 = -1;
            dat_0b3338 = -1;
            dat_0b333c = 0;
            if (e->key == 1) {
                n = widget2_hit_test(e->p.x, e->p.y);
                if (n != -1 && !widget2_test_flags(n, 2)) {
                    gui_pressed_kind = 2;
                    gui_pressed_index = n;
                }
                if (gui_pressed_index != -1) {
                    if (widget2_test_flags(gui_pressed_index, 4))
                        widget2_set_flags(gui_pressed_index, 4, 0);
                    else
                        widget2_set_flags(gui_pressed_index, 4, 1);
                    widget2_draw_one(gui_pressed_index);
                    return 1;
                }
            }
            break;
        case 2:
            n = widget2_hit_test(e->p.x, e->p.y);
            if (e->key == 1 && n != -1 && !widget2_test_flags(n, 2)) {
                gui_pressed_kind = 2;
                gui_pressed_index = n;
                widget2_set_flags(n, 4, 1);
                widget2_draw_one(gui_pressed_index);
            } else if (n == -1) {
                if (dat_0b3334 == (signed char)2) {
                    dat_0b3338 = n;
                    dat_0b3334 = -1;
                    dat_0b333c = get_ticks();
                    return 0;
                }
            } else if (n != dat_0b3338 || dat_0b3334 != (signed char)2) {
                dat_0b3338 = n;
                dat_0b3334 = 2;
                dat_0b333c = get_ticks();
                return 0;
            }
            break;
        }
    } else {
        if (e->type == 8 || e->type == 2 && e->key == 0) {
            p.x = (dat_0e47b0[gui_pressed_index].x1 + dat_0e47b0[gui_pressed_index].x2) / 2;
            p.y = (dat_0e47b0[gui_pressed_index].y1 + dat_0e47b0[gui_pressed_index].y2) / 2;
            sub_015ca0(0x2000, 4, gui_pressed_index, p, 0);
            gui_pressed_index = -1;
            gui_pressed_kind = -1;
            return 1;
        }
        if (e->type == 2) {
            n = widget2_hit_test(e->p.x, e->p.y);
            if (n != gui_pressed_index && !widget2_test_flags(n, 2)) {
                widget2_set_flags(gui_pressed_index, 4, 0);
                widget2_draw_one(gui_pressed_index);
                gui_pressed_index = n;
                if (n == -1)
                    gui_pressed_kind = -1;
                else {
                    widget2_set_flags(n, 4, 1);
                    widget2_draw_one(gui_pressed_index);
                }
            }
            return 1;
        }
    }
    return 0;
}
