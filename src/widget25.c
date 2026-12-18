/* GUI widgets of kind 2 (hot rectangles with a picture), SC3.EXE 0x26010-0x2619F: drawing one - its
   picture (or black), a frame white when it is highlighted, grey otherwise; the widget under a
   point (from the first widget of the topmost group, hidden ones skipped). */
#include "sprite.h"

#pragma pack(1)
struct gui_group {                      /* 0x4C bytes */
    int x, y;                           /* +0x00 */
    char pad8[0xC];
    int w2_base;                        /* +0x14 */
    char pad18[0x34];
};
struct widget2 {                        /* 0x1E bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    unsigned short flags;               /* +0x10 */
    char *tip;                          /* +0x12 */
    unsigned pic;                       /* +0x16: -1 none */
    struct sprite *sprite;              /* +0x1A */
};
#pragma pack()

extern struct widget2 dat_0e47b0[100];
extern int dat_0b3348;                  /* their number */
extern char gui_draw_enabled;                 /* drawing enabled */
extern int gui_group_depth;                  /* the depth of the group stack */
extern struct gui_group gui_groups[];

char widget2_test_flags(int n, unsigned short f);
void draw_begin(void);
void draw_end(void);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
void draw_sprite_at(struct sprite *s, int x, int y);

void widget2_draw_one(int n)
{
    int y2, x1, x2, y1;

    x2 = dat_0e47b0[n].x2;
    y2 = dat_0e47b0[n].y2;
    x1 = dat_0e47b0[n].x1;
    y1 = dat_0e47b0[n].y1;
    if (gui_draw_enabled && !widget2_test_flags(n, 1) && !widget2_test_flags(n, 8)) {
        draw_begin();
        if (dat_0e47b0[n].pic != -1)
            draw_sprite_at(dat_0e47b0[n].sprite, x1 + 1, y1 + 1);
        else {
            set_color(0);
            fill_rect(2, x1, y1, x2, y2);
        }
        set_color(widget2_test_flags(n, 4) ? 0xF : 8);
        fill_rect(1, x1, y1, x2, y2);
        draw_end();
    }
}

int widget2_hit_test(int x, int y)
{
    int n;
    int start;

    start = 0;
    if (gui_group_depth != 0)
        start = gui_groups[gui_group_depth - 1].w2_base;
    for (n = start; n < dat_0b3348; n++)
        if (x >= dat_0e47b0[n].x1 && x < dat_0e47b0[n].x2 && y >= dat_0e47b0[n].y1 && y < dat_0e47b0[n].y2
            && !widget2_test_flags(n, 1))
            return n;
    return -1;
}
