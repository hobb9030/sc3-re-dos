/* GUI widgets of kind 3 (scroll bars), SC3.EXE 0x263D0-0x2646F: widget3_set_flags,
   widget3_test_flags, widget3_draw_all. */
#pragma pack(1)
struct widget3 {                        /* 0x26 bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    char pad10[0x10];
    unsigned short flags;               /* +0x20 */
    char pad22[4];
};
struct gui_group {                      /* 0x4C bytes */
    int x, y;                           /* +0x00 */
    char pad8[0x10];
    int w3_base;                        /* +0x18 */
    char pad1c[0x30];
};
#pragma pack()

extern struct widget3 dat_0e5400[20];
extern int dat_0b334c;                  /* their number */
extern char gui_draw_enabled;
extern int gui_group_depth;
extern struct gui_group gui_groups[];

void *memset(void *p, int c, unsigned n);
void draw_begin(void);
void draw_end(void);
void widget3_draw_one(int n);
void widget3_remove_n(int n);
int widget3_add_one(struct widget3 *w);
void widget3_remove_last(void);

void widget3_set_flags(int n, unsigned short f, char on)
{
    if (n >= 0 && n < dat_0b334c) {
        if (on)
            dat_0e5400[n].flags |= f;
        else
            dat_0e5400[n].flags &= ~f;
        widget3_draw_one(n);
    }
}

char widget3_test_flags(int n, unsigned short f)
{
    return (dat_0e5400[n].flags & f) == f;
}

void widget3_draw_all(void)
{
    int i, start;

    start = 0;
    if (gui_group_depth)
        start = gui_groups[gui_group_depth - 1].w3_base;
    draw_begin();
    for (i = start; i < dat_0b334c; i++)
        widget3_draw_one(i);
    draw_end();
}
