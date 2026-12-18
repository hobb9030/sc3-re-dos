/* GUI widgets of kind 3 (sliders), SC3.EXE 0x24590-0x2496F: declarations shared by wset3*.c. */
#ifndef WSET3_H
#define WSET3_H

#pragma pack(1)
struct widget3 {                        /* 0x26 bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    int step;                           /* +0x10: the visible part of the range */
    int min;                            /* +0x14 */
    int value;                          /* +0x18 */
    int max;                            /* +0x1C */
    unsigned short flags;               /* +0x20 */
    char *label;                        /* +0x22 */
};
struct gui_group {                      /* 0x4C bytes */
    char pad[0x18];
    int w3_base;                        /* +0x18 */
    char pad1c[0x30];
};
#pragma pack()

extern struct widget3 dat_0e5400[20];
extern int dat_0b334c;
extern int gui_group_depth;
extern struct gui_group gui_groups[];

void widget3_draw_one(int n);
void widget3_set_flags(int n, unsigned short f, char on);
char widget3_test_flags(int n, unsigned short f);
void slider_set_step(int n, int v);
int slider_get_step(int n);
int slider_get_min(int n);
int slider_get_value(int n);
int slider_get_max(int n);
void slider_set_label(int n, char *s);

#endif
