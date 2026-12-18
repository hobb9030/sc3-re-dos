/* The GUI engine, SC3.EXE 0x23850-0x23917: forgetting the widget under the mouse, shutting the GUI
   down, removing widgets of kind 6 and the groups. */
#include "sprite.h"

extern int dat_0b3338, dat_0b333c;      /* the widget under the mouse, since when */
extern int dat_0b3358;                  /* widgets of kind 6 */
extern int gui_group_depth;                  /* the depth of the group stack */
extern struct sprite dat_0e5710;
extern char gui_groups[0x98];           /* the group stack */

int get_ticks(void);
void *memset(void *p, int c, unsigned n);
void widget1_remove_all(void);
void widget2_remove_all(void);
void widget3_remove_all(void);
void widget4_remove_all(void);
void widget5_remove_all(void);
void widget6_remove_last(void);
void gui_group_pop(void);
void gui_groups_remove_all(void);
void widget6_remove_n(int n);
void widget6_remove_all(void);
void gui_groups_remove_n(int n);

void gui_hover_reset(void)
{
    dat_0b3338 = -1;
    dat_0b333c = get_ticks();
}

void gui_shutdown(void)
{
    sprite_free(&dat_0e5710);
    gui_groups_remove_all();
    widget1_remove_all();
    widget2_remove_all();
    widget3_remove_all();
    widget4_remove_all();
    widget5_remove_all();
    widget6_remove_all();
}

void widget6_remove_all(void)
{
    widget6_remove_n(dat_0b3358);
}

void widget6_remove_n(int n)
{
    int i;

    for (i = 0; i < n; i++)
        widget6_remove_last();
}

void gui_groups_reset(void)
{
    memset(gui_groups, 0, 0x98);
}

void gui_groups_remove_all(void)
{
    gui_groups_remove_n(gui_group_depth);
}

void gui_groups_remove_n(int n)
{
    int i;

    for (i = 0; i < n; i++)
        gui_group_pop();
}
