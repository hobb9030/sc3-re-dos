/* GUI widgets of kind 1, SC3.EXE 0x25250-0x252B5: widget1_remove_last. */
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
extern char gui_draw_enabled;                 /* drawing of new widgets allowed */
extern int gui_group_depth;                  /* the depth of the group stack */
extern struct gui_group gui_groups[];
extern signed char dat_0b3334;          /* the kind of the widget under the mouse */
extern int dat_0b3338, dat_0b333c;

void *memset(void *p, int c, unsigned n);
struct sprite *get_cached_picture(unsigned id, unsigned count);
int get_ticks(void);
void draw_begin(void);
void draw_end(void);
void widget1_draw_one(int n);
void widget1_remove_n(int n);
int widget1_add_one(struct widget1 *w);
void widget1_remove_last(void);
void widget1_set_flags(int n, unsigned short f, char on);
char widget1_test_flags(int n, unsigned short f);

void widget1_remove_last(void)
{
    int n;

    n = ui_menu2_count - 1;
    if (ui_menu2_count == 0)
        return;
    if (dat_0b3334 == (signed char)1 && n == dat_0b3338) {
        dat_0b3334 = -1;
        dat_0b3338 = -1;
        dat_0b333c = get_ticks();
    }
    memset(&ui_menu2_bar[n], 0, 0x1E);
    ui_menu2_count--;
}
