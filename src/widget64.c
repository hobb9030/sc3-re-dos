/* GUI widget of kind 6 (the clock), SC3.EXE 0x27CE0-0x27FDF: the mouse over the clock and a click
   on it (the click becomes an event 0x2000 when the button is released over it), the date as
   "Day %d, %03d:%02d", drawing the clock, the clock under a point (its right and bottom edges
   inclusive, unlike the other kinds; skipped with flag 2). */
#pragma pack(1)
struct point {
    short x, y;
};
struct gui_group {                      /* 0x4C bytes */
    int x, y;                           /* +0x00 */
    char pad8[0x1C];
    int w6_base;                        /* +0x24 */
    char pad28[0x24];
};
struct widget6 {                        /* 0x16 bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    unsigned short flags;               /* +0x10 */
    int f12;                            /* +0x12 */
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
extern unsigned short world_day, world_time;
extern char dat_0e572e[];               /* the date */
extern char dat_0a6308[];               /* "Day %d, %03d:%02d" */

extern struct widget6 dat_0e56f8[1];
extern int dat_0b3358;                  /* their number, 0 or 1 */
extern int gui_group_depth;                  /* the depth of the group stack */
extern struct gui_group gui_groups[];
extern char gui_draw_enabled;                 /* drawing enabled */

int get_ticks(void);
char widget6_test_flags(int n, unsigned short f);
void draw_begin(void);
void draw_end(void);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
void *load_font(int n);
int text_width(char *s);
void set_text_pos(int x, int y);
void set_text_colors(int fg, int bg);
void draw_text(char *s);
int widget6_hit_test(int x, int y);
void sub_015ca0(int type, int key, int f8, struct point pos, int t);
int sprintf(char *buf, char *fmt, ...);

char widget6_handle_event(struct ev *e)
{
    int n;

    if (gui_pressed_index == -1) {
        switch (e->type) {
        case 4:
            dat_0b3334 = -1;
            dat_0b3338 = -1;
            dat_0b333c = 0;
            if (e->key == 1 && (n = widget6_hit_test(e->p.x, e->p.y)) != -1) {
                gui_pressed_index = n;
                gui_pressed_kind = 6;
                return 1;
            }
            break;
        case 2:
            n = widget6_hit_test(e->p.x, e->p.y);
            if (n == -1) {
                if (dat_0b3334 == (signed char)6) {
                    dat_0b3338 = n;
                    dat_0b3334 = -1;
                    dat_0b333c = get_ticks();
                }
            } else if (n != dat_0b3338 || dat_0b3334 != (signed char)6) {
                dat_0b3338 = n;
                dat_0b3334 = 6;
                dat_0b333c = get_ticks();
                return 0;
            }
            break;
        }
    } else if (e->type == 8) {
        if (widget6_hit_test(e->p.x, e->p.y) != -1)
            sub_015ca0(0x2000, 6, gui_pressed_index, e->p, 0);
        gui_pressed_kind = -1;
        gui_pressed_index = -1;
        return 1;
    }
    return 0;
}

char *clock_format(void)
{
    unsigned short h, m, d;

    d = world_day + 1;
    h = world_time / 100;
    m = world_time % 100;
    sprintf(dat_0e572e, dat_0a6308, d, h, m);
    return dat_0e572e;
}

void widget6_draw_one(int n)
{
    int x1, y1, x2, y2;
    char *s;

    if (gui_draw_enabled && !widget6_test_flags(n, 2)) {
        draw_begin();
        x1 = dat_0e56f8[n].x1;
        x2 = dat_0e56f8[n].x2;
        y1 = dat_0e56f8[n].y1;
        y2 = dat_0e56f8[n].y2;
        set_color(0);
        fill_rect(2, x1, y1, x2, y2);
        set_color(7);
        fill_rect(1, x1, y1, x2, y2);
        s = clock_format();
        load_font(2);
        set_text_pos((x1 + x2 - text_width(s)) / 2 + 2, y1 + 3);
        set_text_colors(0xF, -1);
        draw_text(s);
        draw_end();
    }
}

int widget6_hit_test(int x, int y)
{
    int n;
    int start;

    start = 0;
    if (gui_group_depth != 0)
        start = gui_groups[gui_group_depth - 1].w6_base;
    for (n = start; n < dat_0b3358; n++)
        if (x >= dat_0e56f8[n].x1 && x <= dat_0e56f8[n].x2 && y >= dat_0e56f8[n].y1 && y <= dat_0e56f8[n].y2
            && !widget6_test_flags(n, 2))
            return n;
    return -1;
}
