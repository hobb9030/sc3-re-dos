/* GUI widgets of kind 2 (hot rectangles with a picture and a tip), SC3.EXE 0x25C70-0x25D3F:
   widget2_set_flags, widget2_test_flags, widget2_draw_all. */
#include "sprite.h"

#pragma pack(1)
struct widget2 {                        /* 0x1E bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    unsigned short flags;               /* +0x10 */
    short pad12;
    short pad14;
    unsigned pic;                       /* +0x16: -1 none */
    struct sprite *sprite;              /* +0x1A */
};
struct gui_group {                      /* 0x4C bytes */
    int x, y;                           /* +0x00 */
    char pad8[0xC];
    int w2_base;                        /* +0x14 */
    char pad18[0x34];
};
#pragma pack()

extern struct widget2 dat_0e47b0[100];
extern int dat_0b3348;                  /* their number */
extern char gui_draw_enabled;
extern int gui_group_depth;
extern struct gui_group gui_groups[];

void *memset(void *p, int c, unsigned n);
struct sprite *get_cached_picture(unsigned id, unsigned count);
void draw_begin(void);
void draw_end(void);
void widget2_draw_one(int n);
void widget2_remove_n(int n);
int widget2_add_one(struct widget2 *w);
void widget2_remove_last(void);

void widget2_set_flags(int n, unsigned short f, char on)
{
    if (n >= 0 && n < dat_0b3348) {
        if (on)
            dat_0e47b0[n].flags |= f;
        else
            dat_0e47b0[n].flags &= ~f;
        widget2_draw_one(n);
    }
}

char widget2_test_flags(int n, unsigned short f)
{
    return (dat_0e47b0[n].flags & f) == f;
}

void widget2_draw_all(void)
{
    int i, start;

    start = 0;
    if (gui_group_depth)
        start = gui_groups[gui_group_depth - 1].w2_base;
    draw_begin();
    for (i = start; i < dat_0b3348; i++)
        widget2_draw_one(i);
    draw_end();
}
