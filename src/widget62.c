/* GUI widget of kind 6 (the clock), SC3.EXE 0x27C40-0x27CDF: widget6_set_flags,
   widget6_test_flags, widget6_draw_all. */
#pragma pack(1)
struct widget6 {                        /* 0x16 bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    unsigned short flags;               /* +0x10 */
    char pad12[4];
};
struct gui_group {                      /* 0x4C bytes */
    int x, y;                           /* +0x00 */
    char pad8[0x1C];
    int w6_base;                        /* +0x24 */
    char pad28[0x24];
};
#pragma pack()

extern struct widget6 dat_0e56f8[1];
extern int dat_0b3358;                  /* 0 or 1 */
extern char gui_draw_enabled;
extern int gui_group_depth;
extern signed char dat_0b3334;
extern int dat_0b3338, dat_0b333c;
extern struct gui_group gui_groups[];

void *memset(void *p, int c, unsigned n);
int get_ticks(void);
void draw_begin(void);
void draw_end(void);
void widget6_draw_one(int n);
int widget6_add_one(struct widget6 *w);

void widget6_set_flags(int n, unsigned short f, char on)
{
    if (n >= 0 && n < dat_0b3358) {
        if (on)
            dat_0e56f8[n].flags |= f;
        else
            dat_0e56f8[n].flags &= ~f;
        widget6_draw_one(n);
    }
}

char widget6_test_flags(int n, unsigned short f)
{
    return (dat_0e56f8[n].flags & f) == f;
}

void widget6_draw_all(void)
{
    int i, start;

    start = 0;
    if (gui_group_depth)
        start = gui_groups[gui_group_depth - 1].w6_base;
    draw_begin();
    for (i = start; i < dat_0b3358; i++)
        widget6_draw_one(i);
    draw_end();
}
