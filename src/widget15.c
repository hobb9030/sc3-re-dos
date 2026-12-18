/* GUI widgets of kind 1 (buttons with a picture), SC3.EXE 0x25990-0x25A4F: the button under a
   point (its size from the current frame of its picture, 0x22 square without one; from the first
   button of the topmost group, hidden ones skipped). */
#include "sprite.h"

#pragma pack(1)
struct widget1 {                        /* 0x1E bytes */
    int x, y;                           /* +0x00 */
    int frames;                         /* +0x08 */
    int frame;                          /* +0x0C */
    unsigned short flags;               /* +0x10: 2 drawn, 0x10 disabled */
    short pad12;
    short pad14;
    unsigned pic;                       /* +0x16: -1 none */
    struct sprite *sprite;              /* +0x1A */
};
struct gui_group {                      /* 0x4C bytes */
    int x, y;                           /* +0x00 */
    char pad8[8];
    int w1_base;                        /* +0x10 */
    char pad14[0x38];
};
#pragma pack()

extern struct widget1 ui_menu2_bar[16];
extern int ui_menu2_count;
extern int gui_group_depth;                  /* the depth of the group stack */
extern struct gui_group gui_groups[];

char widget1_test_flags(int n, unsigned short f);

int widget1_hit_test(int x, int y)
{
    int n;
    int start;
    int i;
    int w;
    int h;

    start = 0;
    if (gui_group_depth != 0)
        start = gui_groups[gui_group_depth - 1].w1_base;
    for (n = start; n < ui_menu2_count; n++) {
        if (ui_menu2_bar[n].pic != -1) {
            i = ui_menu2_bar[n].frame;
            w = ui_menu2_bar[n].sprite->frames[i].w;
            h = ui_menu2_bar[n].sprite->frames[i].h;
        } else
            h = w = 0x22;
        if (x >= ui_menu2_bar[n].x && x < ui_menu2_bar[n].x + w && y >= ui_menu2_bar[n].y
            && y < ui_menu2_bar[n].y + h && !widget1_test_flags(n, 1))
            return n;
    }
    return -1;
}
