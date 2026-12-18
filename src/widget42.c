/* GUI widgets of kind 4 (bars), SC3.EXE 0x26FD0-0x2706F: widget4_set_flags, widget4_test_flags,
   widget4_draw_all. */
#pragma pack(1)
struct widget4 {                        /* 0x2A bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    char pad10[0xC];
    unsigned short flags;               /* +0x1C */
    char pad1e[0xC];
};
struct gui_group {                      /* 0x4C bytes */
    int x, y;                           /* +0x00 */
    char pad8[0x14];
    int w4_base;                        /* +0x1C */
    char pad20[0x2C];
};
#pragma pack()

extern struct widget4 dat_0e3748[100];
extern int dat_0b3350;                  /* their number */
extern char gui_draw_enabled;
extern int gui_group_depth;
extern struct gui_group gui_groups[];

void *memset(void *p, int c, unsigned n);
void draw_begin(void);
void draw_end(void);
void widget4_draw_one(int n);
void widget4_remove_n(int n);
int widget4_add_one(struct widget4 *w);
void widget4_remove_last(void);

void widget4_set_flags(int n, unsigned short f, char on)
{
    if (n >= 0 && n < dat_0b3350) {
        if (on)
            dat_0e3748[n].flags |= f;
        else
            dat_0e3748[n].flags &= ~f;
        widget4_draw_one(n);
    }
}

char widget4_test_flags(int n, unsigned short f)
{
    return (dat_0e3748[n].flags & f) == f;
}

void widget4_draw_all(void)
{
    int i, start;

    start = 0;
    if (gui_group_depth)
        start = gui_groups[gui_group_depth - 1].w4_base;
    draw_begin();
    for (i = start; i < dat_0b3350; i++)
        widget4_draw_one(i);
    draw_end();
}
