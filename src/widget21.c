/* GUI widgets of kind 2 (hot rectangles with a picture and a tip), SC3.EXE 0x25AF0-0x25BEF:
   widget2_add_one. The count bumped as `dat_0b3348++` after the bound checks (with `= n + 1` the
   record address is mov+add, or the store moves; `= n; += 1` matches too). */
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

int widget2_add_one(struct widget2 *w)
{
    char save;
    int n;

    save = gui_draw_enabled;
    gui_draw_enabled = 0;
    n = dat_0b3348;
    if (!w)
        return -1;
    if (n == 100)
        return -1;
    dat_0b3348++;
 dat_0e47b0[n] = *w;
    if (gui_group_depth) {
        dat_0e47b0[n].x1 += gui_groups[gui_group_depth - 1].x;
        dat_0e47b0[n].y1 += gui_groups[gui_group_depth - 1].y;
        dat_0e47b0[n].x2 += gui_groups[gui_group_depth - 1].x;
        dat_0e47b0[n].y2 += gui_groups[gui_group_depth - 1].y;
    }
    if (dat_0e47b0[n].pic != -1)
        dat_0e47b0[n].sprite = get_cached_picture(dat_0e47b0[n].pic, 1);
    gui_draw_enabled = save;
    return n;
}
