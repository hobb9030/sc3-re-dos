/* GUI widgets of kind 1, draft: widget1_handle_event (0x253A0; the press branch shares its tail
   with the move branch in ours, not in the original; registers of the frame size) - the mouse over a
   button, pressing it (drawn pressed while the mouse stays on it, the size from its current
   frame or 0x22 without a picture) and the release over it - the next frame and an event 0x2000.
   Tried (wave 3, 24.11): 97 -> 63 with separate locals for the move part (`unsigned h2, w2;`
   before `unsigned w, h;`, its own `struct frame *f2`; gives the original registers there)
   and the move branch as `if (in) { if (!test(4)) {..; return 1;} } else if (!test(8))
   {..}`. Left: wcc386 cross-jumps the three identical tails `set_flags(idx, X, 0);
   draw_one(idx); return 1;` (press, move-in, move-out) into one; the original keeps all
   three. `break` / extra `return 0` in the press case, nested return forms, four
   declaration orders - no gain. */
#pragma pack(1)
struct point {
    short x, y;
};
struct frame {                          /* 0x11 bytes */
    char pad[4];
    unsigned short w;                   /* +0x04 */
    unsigned short h;                   /* +0x06 */
    char pad8[9];
};
struct sprite {
    char pad[8];
    struct frame *frames;               /* +0x08 */
};
struct widget1 {                        /* 0x1E bytes */
    int x, y;                           /* +0x00 */
    int frames;                         /* +0x08 */
    int frame;                          /* +0x0C */
    unsigned short flags;               /* +0x10 */
    char *tip;                          /* +0x12 */
    unsigned pic;                       /* +0x16 */
    struct sprite *sprite;              /* +0x1A */
};
struct ev {
    unsigned type;
    int key;                            /* +0x04 */
    int f8;
    struct point p;                     /* +0x0C */
};
#pragma pack()

extern struct widget1 ui_menu2_bar[16];
extern int gui_pressed_index;                  /* the widget being pressed, -1 none */
extern signed char gui_pressed_kind;          /* its kind */
extern signed char dat_0b3334;          /* the kind of the widget under the mouse */
extern int dat_0b3338, dat_0b333c;      /* the widget under the mouse, since when */

int get_ticks(void);
int widget1_hit_test(short x, short y);
char widget1_test_flags(int n, unsigned short f);
void widget1_set_flags(int n, unsigned short f, char on);
void widget1_draw_one(int n);
void play_sfx(unsigned short sfx, int a, int b);
void sub_015ca0(int type, int key, int f8, struct point pos, int t);

char widget1_handle_event(struct ev *e)
{
    int n;
    unsigned h2, w2;
    unsigned w, h;
    struct frame *f;
    struct frame *f2;

    if (gui_pressed_index == -1) {
        switch (e->type) {
        case 4:
            dat_0b3334 = -1;
            dat_0b3338 = -1;
            dat_0b333c = 0;
            if (e->key == 1) {
                n = widget1_hit_test(e->p.x, e->p.y);
                if (n != -1 && !widget1_test_flags(n, 2)) {
                    gui_pressed_index = n;
                    gui_pressed_kind = 1;
                }
                if (gui_pressed_index != -1) {
                    play_sfx(0xF10, 1, 0);
                    widget1_set_flags(gui_pressed_index, 4, 1);
                    widget1_set_flags(gui_pressed_index, 8, 0);
                    widget1_draw_one(gui_pressed_index);
                    return 1;
                }
            }
            break;
        case 2:
            n = widget1_hit_test(e->p.x, e->p.y);
            if (n == -1) {
                if (dat_0b3334 == (signed char)1) {
                    dat_0b3338 = n;
                    dat_0b3334 = -1;
                    dat_0b333c = get_ticks();
                }
            } else if (n != dat_0b3338 || dat_0b3334 != (signed char)1) {
                dat_0b3338 = n;
                dat_0b3334 = 1;
                dat_0b333c = get_ticks();
                return 0;
            }
            break;
        }
        return 0;
    }
    if (e->type == 8 || e->type == 2 && e->key == 0) {
        if (ui_menu2_bar[gui_pressed_index].pic != -1) {
            f = &ui_menu2_bar[gui_pressed_index].sprite->frames[ui_menu2_bar[gui_pressed_index].frame];
            w = f->w;
            h = f->h;
        } else {
            w = 0x22;
            h = 0x22;
        }
        if (ui_menu2_bar[gui_pressed_index].x <= e->p.x && e->p.x < (int)(w + ui_menu2_bar[gui_pressed_index].x)
            && ui_menu2_bar[gui_pressed_index].y <= e->p.y && e->p.y < (int)(h + ui_menu2_bar[gui_pressed_index].y)) {
            widget1_set_flags(gui_pressed_index, 8, 1);
            widget1_set_flags(gui_pressed_index, 4, 0);
            if (++ui_menu2_bar[gui_pressed_index].frame == ui_menu2_bar[gui_pressed_index].frames)
                ui_menu2_bar[gui_pressed_index].frame = 0;
            widget1_draw_one(gui_pressed_index);
            sub_015ca0(0x2000, 3, gui_pressed_index, e->p, 0);
        }
        gui_pressed_kind = -1;
        gui_pressed_index = -1;
        return 1;
    }
    if (e->type != 2)
        return 0;
    if (ui_menu2_bar[gui_pressed_index].pic != -1) {
        f2 = &ui_menu2_bar[gui_pressed_index].sprite->frames[ui_menu2_bar[gui_pressed_index].frame];
        w2 = f2->w;
        h2 = f2->h;
    } else {
        w2 = 0x22;
        h2 = 0x22;
    }
    if (ui_menu2_bar[gui_pressed_index].x <= e->p.x && e->p.x < (int)(w2 + ui_menu2_bar[gui_pressed_index].x)
        && ui_menu2_bar[gui_pressed_index].y <= e->p.y && e->p.y < (int)(h2 + ui_menu2_bar[gui_pressed_index].y)) {
        if (!widget1_test_flags(gui_pressed_index, 4)) {
            widget1_set_flags(gui_pressed_index, 4, 1);
            widget1_set_flags(gui_pressed_index, 8, 0);
            widget1_draw_one(gui_pressed_index);
            return 1;
        }
    } else if (!widget1_test_flags(gui_pressed_index, 8)) {
        widget1_set_flags(gui_pressed_index, 8, 1);
        widget1_set_flags(gui_pressed_index, 4, 0);
        widget1_draw_one(gui_pressed_index);
    }
    return 1;
}
