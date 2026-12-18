/* GUI widgets of kind 5 (text labels), SC3.EXE 0x27A00-0x27A8F: the label under a point. */
#pragma pack(1)
struct widget5 {                        /* 0x22 bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    int value;                          /* +0x10 */
    unsigned short flags;               /* +0x14 */
    char pad16[0xC];
};
struct gui_group {                      /* 0x4C bytes */
    int x, y;                           /* +0x00 */
    char pad8[0x18];
    int w5_base;                        /* +0x20 */
    char pad24[0x28];
};
#pragma pack()

extern struct widget5 dat_0e2820[100];
extern int dat_0b3354;                  /* their number */
extern int gui_group_depth;                  /* the depth of the group stack */
extern struct gui_group gui_groups[];

char widget5_test_flags(int n, unsigned short f);

int widget5_hit_test(int x, int y)
{
    int n;
    int start;

    start = 0;
    if (gui_group_depth != 0)
        start = gui_groups[gui_group_depth - 1].w5_base;
    for (n = start; n < dat_0b3354; n++)
        if (x >= dat_0e2820[n].x1 && x < dat_0e2820[n].x2 && y >= dat_0e2820[n].y1 && y < dat_0e2820[n].y2
            && !widget5_test_flags(n, 1))
            return n;
    return -1;
}
