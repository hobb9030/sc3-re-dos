/* GUI widgets of kind 5 (text labels), SC3.EXE 0x27620-0x2770F: widget5_get_value,
   widget5_set_flags, widget5_test_flags, widget5_draw_all. */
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
extern char gui_draw_enabled;
extern int gui_group_depth;
extern signed char dat_0b3334;
extern int dat_0b3338, dat_0b333c;
extern struct gui_group gui_groups[];

void *memset(void *p, int c, unsigned n);
int get_ticks(void);
void draw_begin(void);
void draw_end(void);
void widget5_draw_one(int n);
void widget5_remove_n(int n);
int widget5_add_one(struct widget5 *w);
void widget5_remove_last(void);

int widget5_get_value(int n)
{
    return dat_0e2820[n].value;
}

void widget5_set_flags(int n, unsigned short f, char on)
{
    if (n >= 0 && n < dat_0b3354) {
        if (on)
            dat_0e2820[n].flags |= f;
        else
            dat_0e2820[n].flags &= ~f;
        widget5_draw_one(n);
    }
}

char widget5_test_flags(int n, unsigned short f)
{
    return (dat_0e2820[n].flags & f) == f;
}

void widget5_draw_all(void)
{
    int i, start;

    start = 0;
    if (gui_group_depth)
        start = gui_groups[gui_group_depth - 1].w5_base;
    draw_begin();
    for (i = start; i < dat_0b3354; i++)
        widget5_draw_one(i);
    draw_end();
}
