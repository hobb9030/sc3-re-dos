/* GUI widgets of kind 2 (hot rectangles with a picture and a tip), SC3.EXE 0x25A50-0x25AEF:
   widget2_reset, widget2_remove_all, widget2_remove_n, widget2_add_n. */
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

void widget2_reset(void)
{
    memset(dat_0e47b0, 0, 0xBB8);
}

void widget2_remove_all(void)
{
    widget2_remove_n(dat_0b3348);
}

void widget2_remove_n(int n)
{
    int i;

    for (i = 0; i < n; i++)
        widget2_remove_last();
}

int widget2_add_n(struct widget2 *w, int n)
{
    int first, i;

    first = dat_0b3348;
    if (!w)
        return -1;
    for (i = 0; i < n && dat_0b3348 < 100; i++)
        widget2_add_one(&w[i]);
    if (i < n)
        return -1;
    return first;
}
