/* GUI widgets of kind 1, SC3.EXE 0x24380-0x2440F: widget1_set_picture_group (falls through into
   the next), widget1_set_picture. The result of the flag test is kept in a local char first:
   the record offset is then a lea into ecx, as in the original. */
#include "sprite.h"

#pragma pack(1)
struct widget1 {                        /* 0x1E bytes */
    int x, y;                           /* +0x00 */
    int frames;                         /* +0x08 */
    int frame;                          /* +0x0C */
    unsigned short flags;               /* +0x10 */
    char *tip;                          /* +0x12 */
    unsigned pic;                       /* +0x16 */
    struct sprite *sprite;              /* +0x1A */
};
struct gui_group {                      /* 0x4C bytes */
    char pad[0x10];
    int w1_base;                        /* +0x10 */
    char pad14[0x38];
};
#pragma pack()

extern struct widget1 ui_menu2_bar[16];
extern int ui_menu2_count;
extern int gui_group_depth;
extern struct gui_group gui_groups[];

struct sprite *get_cached_picture(unsigned id, unsigned count);
void widget1_draw_one(int n);
void widget1_set_flags(int n, unsigned short f, char on);
char widget1_test_flags(int n, unsigned short f);
void widget1_set_frame(int n, int frame);
int widget1_get_frame(int n);
void widget1_set_tip(int n, char *tip);
void widget1_set_picture(int n, unsigned pic);

void widget1_set_picture_group(int g, int n, unsigned pic)
{
    widget1_set_picture((gui_group_depth ? gui_groups[g].w1_base : 0) + n, pic);
}

void widget1_set_picture(int n, unsigned pic)
{
    int frames;
    char dis;

    ui_menu2_bar[n].pic = pic;
    dis = widget1_test_flags(n, 0x10);
    frames = ui_menu2_bar[n].frames + (dis != 0);
    if (ui_menu2_bar[n].pic != -1)
        ui_menu2_bar[n].sprite = get_cached_picture(ui_menu2_bar[n].pic, frames);
    widget1_draw_one(n);
}
