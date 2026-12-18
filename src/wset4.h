/* GUI widgets of kind 4 (bars), SC3.EXE 0x24A70-0x24DCF: declarations shared by wset4*.c. */
#ifndef WSET4_H
#define WSET4_H

#pragma pack(1)
struct widget4 {                        /* 0x2A bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    int min;                            /* +0x10 */
    int value;                          /* +0x14 */
    int max;                            /* +0x18 */
    unsigned short flags;               /* +0x1C */
    int color_full;                     /* +0x1E */
    int color_empty;                    /* +0x22 */
    int f26;                            /* +0x26 */
};
struct gui_group {                      /* 0x4C bytes */
    char pad[0x1C];
    int w4_base;                        /* +0x1C */
    char pad20[0x2C];
};
#pragma pack()

extern struct widget4 dat_0e3748[100];
extern int dat_0b3350;
extern int gui_group_depth;
extern struct gui_group gui_groups[];

void widget4_draw_one(int n);
void widget4_set_flags(int n, unsigned short f, char on);
char widget4_test_flags(int n, unsigned short f);
int bar_get_min(int n);
int bar_get_value(int n);
int bar_get_max(int n);
void bar_set_color_full(int n, int c);
void bar_set_color_empty(int n, int c);
void bar_set_f26(int n, int v);
struct widget4 *widget4_ptr_n(int n);

#endif
