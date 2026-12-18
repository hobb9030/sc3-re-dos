/* GUI widgets of kind 3 (sliders), SC3.EXE 0x26D10-0x26D8F: the slider under a point (from the first
   slider of the topmost group, hidden ones skipped). */
#pragma pack(1)
struct widget3 {                        /* 0x26 bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    int step;                           /* +0x10 */
    int min;                            /* +0x14 */
    int value;                          /* +0x18 */
    int max;                            /* +0x1C */
    unsigned short flags;               /* +0x20: 4 vertical, 8 horizontal */
    char *label;                        /* +0x22 */
};
struct gui_group {                      /* 0x4C bytes */
    char pad[0x18];
    int w3_base;                        /* +0x18 */
    char pad1c[0x30];
};
#pragma pack()

extern struct widget3 dat_0e5400[20];
extern int dat_0b334c;                  /* their number */
extern int gui_group_depth;                  /* the depth of the group stack */
extern struct gui_group gui_groups[];

char widget3_test_flags(int n, unsigned short f);

int widget3_hit_test(int x, int y)
{
    int n;
    int start;

    start = 0;
    if (gui_group_depth != 0)
        start = gui_groups[gui_group_depth - 1].w3_base;
    for (n = start; n < dat_0b334c; n++)
        if (x >= dat_0e5400[n].x1 && x < dat_0e5400[n].x2 && y >= dat_0e5400[n].y1 && y < dat_0e5400[n].y2
            && !widget3_test_flags(n, 1))
            return n;
    return -1;
}
