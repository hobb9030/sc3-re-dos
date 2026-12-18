/* The GUI engine, groups of widgets, SC3.EXE 0x23B60-0x23E2F: declarations shared by guigrp2.c,
   guigrp3.c and wip/guigrwip.c. */
#ifndef GUIGRP_H
#define GUIGRP_H

#pragma pack(1)
struct sprite {
    char pad[0x1E];
};
struct gui_group {                      /* 0x4C bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    int base[6];                        /* +0x10: the first widget of each kind */
    unsigned short flags;               /* +0x28 */
    char *title;                        /* +0x2A */
    struct sprite save;                 /* +0x2E: the screen under the group */
};
#pragma pack()

extern struct gui_group gui_groups[];
extern int gui_group_depth;                  /* the number of open groups */
extern int ui_menu2_count;              /* widgets of kind 1 */
extern int dat_0b3348, dat_0b334c, dat_0b3350, dat_0b3354, dat_0b3358;

void draw_sprite_at(struct sprite *s, int x, int y);
void sprite_free(struct sprite *s);
void *memset(void *p, int c, unsigned n);
void clock_resume(void);
void widget1_remove_n(int n);
void widget2_remove_n(int n);
void widget3_remove_n(int n);
void widget4_remove_n(int n);
void widget5_remove_n(int n);
void widget6_remove_n(int n);
void gui_group_draw(int g);

void gui_group_pop(void);
struct gui_group *gui_group_ptr(int g);
void gui_group_set_flags(int g, unsigned short f, char on);
char gui_group_test_flag(int g, unsigned short f);
void gui_group_set_title(int g, char *title);
int gui_group_array_base(int g, char kind);
int gui_group_array_count(int g, char kind);
void gui_group_redraw(void);

#endif
