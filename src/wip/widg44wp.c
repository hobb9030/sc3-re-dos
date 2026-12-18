/* GUI widgets of kind 4 (bars), drafts: widget4_fill_pos, widget4_draw_one (stripes of 3 pixels,
   vertical or horizontal), widget4_hit_test (the original tests the count from a register on
   entry and from memory at the bottom of the loop).
   widget4_fill_pos matched (wave 3, 24.11): `m = min; if (m >= max) pos = x1; else pos = x1 +
   (x2 - x1) * (value - m) / (max - m);` (the vertical one with `(value - m) * (y2 - y1)`).
   widget4_draw_one (wave 3) 170 -> 81, rewritten from the asm: `if (flags(8))` first (the
   old draft tested `!flags(8)`, wrong block order; flag 8 = horizontal stripes
   `fill_rect(2, x1, y1, b, y2)` with x1 itself moving; otherwise vertical `fill_rect(2, x1, y, x1, b)` with a copy y of y1 - x1 twice is
   the original's), fill_rect takes int parameters here (no movsx), new locals dx/dy/w/h.
   Left: the original keeps n*0x2a in ebp and pos in memory (spilling n*0x2a to a new slot
   for each loop); ours keeps pos in ebp and n*0x2a in memory. In-place `pos -= x1` /
   `y1 += 3`, three declaration orders, permute.py 8 rounds - no gain. */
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
void fill_rect(int mode, int x1, int y1, int x2, int y2);
int get_ticks(void);
char widget4_test_flags(int n, unsigned short f);
int widget4_hit_test(int x, int y);

void widget4_draw_one(int n)
{
    int i, b, y;
    int x1, y1, x2, y2;
    int pos, dx, dy, w, h;

    if (gui_draw_enabled && !widget4_test_flags(n, 1)) {
        y1 = dat_0e3748[n].y1;
        x2 = dat_0e3748[n].x2;
        y2 = dat_0e3748[n].y2;
        x1 = dat_0e3748[n].x1;
        pos = widget4_fill_pos(n);
        draw_begin();
        if (widget4_test_flags(n, 0x10)) {
            set_color(0);
            fill_rect(2, x1, y1, x2, y2);
            if (dat_0e3748[n].value != dat_0e3748[n].min) {
                if (widget4_test_flags(n, 8)) {
                    dx = pos - x1;
                    w = x2 - x1;
                    b = x1 + 1;
                    for (i = 0; i < w; i += 3) {
                        set_color(i < dx ? dat_0e3748[n].color_full : dat_0e3748[n].color_empty);
                        fill_rect(2, x1, y1, b, y2);
                        x1 += 3;
                        b += 3;
                    }
                } else {
                    dy = pos - y1;
                    h = y2 - y1;
                    b = y1 + 1;
                    y = y1;
                    for (i = 0; i < h; i += 3) {
                        set_color(i < dy ? dat_0e3748[n].color_full : dat_0e3748[n].color_empty);
                        fill_rect(2, x1, y, x1, b);
                        b += 3;
                        y += 3;
                    }
                }
            }
        }
        draw_end();
    }
}

int widget4_hit_test(int x, int y)
{
    int n;
    int count;

    n = 0;
    if (gui_group_depth != 0)
        n = gui_groups[gui_group_depth - 1].w4_base;
    count = dat_0b3350;
    for (; n < count; n++)
        if (dat_0e3748[n].x1 <= x && x < dat_0e3748[n].x2 && dat_0e3748[n].y1 <= y && y < dat_0e3748[n].y2
            && !widget4_test_flags(n, 1))
            return n;
    return -1;
}
