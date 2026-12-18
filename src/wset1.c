/* GUI widgets of kind 1, SC3.EXE 0x24260-0x2437F: widget1_set_frame_group, widget1_set_frame,
   widget1_get_frame_group, widget1_get_frame, widget1_set_flags_group, widget1_test_flags_group,
   widget1_set_tip_group, widget1_set_tip. */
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

void widget1_set_frame_group(int g, int n, int frame)
{
    widget1_set_frame((gui_group_depth ? gui_groups[g].w1_base : 0) + n, frame);
}

void widget1_set_frame(int n, int frame)
{
    if (n >= 0 && n < ui_menu2_count)
        ui_menu2_bar[n].frame = frame;
}

int widget1_get_frame_group(int g, int n)
{
    return widget1_get_frame((gui_group_depth ? gui_groups[g].w1_base : 0) + n);
}

int widget1_get_frame(int n)
{
    return ui_menu2_bar[n].frame;
}

void widget1_set_flags_group(int g, int n, unsigned short f, char on)
{
    widget1_set_flags((gui_group_depth ? gui_groups[g].w1_base : 0) + n, f, on);
}

char widget1_test_flags_group(int g, int n, unsigned short f)
{
    return widget1_test_flags((gui_group_depth ? gui_groups[g].w1_base : 0) + n, f);
}

void widget1_set_tip_group(int g, int n, char *tip)
{
    widget1_set_tip((gui_group_depth ? gui_groups[g].w1_base : 0) + n, tip);
}

void widget1_set_tip(int n, char *tip)
{
    ui_menu2_bar[n].tip = tip;
}
