/* GUI widgets of kind 4 (bars), SC3.EXE 0x27070-0x2710F: the mouse over a bar (the hovered widget and
   since when). */
#pragma pack(1)
struct widget4 {                        /* 0x2A bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    int min;                            /* +0x10 */
    int value;                          /* +0x14 */
    int max;                            /* +0x18 */
    unsigned short flags;               /* +0x1C: 1 hidden, 4 vertical, 8 horizontal, 0x10 drawn */
    int color_full;                     /* +0x1E */
    int color_empty;                    /* +0x22 */
    char pad26[4];
};
struct gui_group {                      /* 0x4C bytes */
    int x, y;                           /* +0x00 */
    char pad8[0x14];
    int w4_base;                        /* +0x1C */
    char pad20[0x2C];
};
struct ev {
    unsigned type;
    int key;
    int f8;
    short x, y;                         /* +0x0C */
};
#pragma pack()

extern struct widget4 dat_0e3748[100];
extern int dat_0b3350;                  /* their number */
extern char gui_draw_enabled;                 /* drawing enabled */
extern int gui_group_depth;                  /* the number of groups */
extern struct gui_group gui_groups[];
extern int gui_pressed_index;                  /* the widget being dragged, -1 none */
extern signed char dat_0b3334;          /* the kind of the widget under the mouse */
extern int dat_0b3338, dat_0b333c;      /* the widget under the mouse, since when */

void draw_begin(void);
void draw_end(void);
int set_color(short c);
void fill_rect(int mode, short x1, short y1, short x2, short y2);
int get_ticks(void);
char widget4_test_flags(int n, unsigned short f);
int widget4_hit_test(int x, int y);

char widget4_handle_event(struct ev *e)
{
    int n;

    if (gui_pressed_index == -1)
        switch (e->type) {
        case 4:
            dat_0b3334 = -1;
            dat_0b3338 = -1;
            dat_0b333c = 0;
            break;
        case 2:
            n = widget4_hit_test(e->x, e->y);
            if (n == -1) {
                if (dat_0b3334 != (signed char)4)
                    return 0;
                dat_0b3338 = n;
                dat_0b3334 = -1;
            } else {
                if (n == dat_0b3338 && dat_0b3334 == (signed char)4)
                    return 0;
                dat_0b3338 = n;
                dat_0b3334 = 4;
            }
            dat_0b333c = get_ticks();
            break;
        }
    return 0;
}
