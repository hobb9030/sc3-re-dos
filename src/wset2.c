/* GUI widgets of kind 2, SC3.EXE 0x24450-0x2454F: flags, tip and picture by index and by index in
   a group (the group variants of the tip and the picture fall through into the plain ones). */
#include "sprite.h"

#pragma pack(1)
struct widget2 {                        /* 0x1E bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    unsigned short flags;               /* +0x10 */
    char *tip;                          /* +0x12 */
    unsigned pic;                       /* +0x16: -1 none */
    struct sprite *sprite;              /* +0x1A */
};
struct gui_group {                      /* 0x4C bytes */
    char pad[0x14];
    int w2_base;                        /* +0x14 */
    char pad18[0x34];
};
#pragma pack()

extern struct widget2 dat_0e47b0[100];
extern int dat_0b3348;
extern int gui_group_depth;
extern struct gui_group gui_groups[];

struct sprite *get_cached_picture(unsigned id, unsigned count);
void widget2_draw_one(int n);
void widget2_set_flags(int n, unsigned short f, char on);
char widget2_test_flags(int n, unsigned short f);
void widget2_set_tip(int n, char *tip);
void widget2_set_picture(int n, unsigned pic);

void widget2_set_flags_group(int g, int n, unsigned short f, char on)
{
    widget2_set_flags((gui_group_depth ? gui_groups[g].w2_base : 0) + n, f, on);
}

char widget2_test_flags_group(int g, int n, unsigned short f)
{
    return widget2_test_flags((gui_group_depth ? gui_groups[g].w2_base : 0) + n, f);
}

void widget2_set_tip_group(int g, int n, char *tip)
{
    widget2_set_tip((gui_group_depth ? gui_groups[g].w2_base : 0) + n, tip);
}

void widget2_set_tip(int n, char *tip)
{
    if (n >= 0 && n < dat_0b3348)
        dat_0e47b0[n].tip = tip;
}

void widget2_set_picture_group(int g, int n, unsigned pic)
{
    widget2_set_picture((gui_group_depth ? gui_groups[g].w2_base : 0) + n, pic);
}

void widget2_set_picture(int n, unsigned pic)
{
    if (n >= -1 && n < dat_0b3348) {
        dat_0e47b0[n].pic = pic;
        if (dat_0e47b0[n].pic != -1)
            dat_0e47b0[n].sprite = get_cached_picture(dat_0e47b0[n].pic, 1);
        widget2_draw_one(n);
    }
}
