/* GUI widget of kind 6 (the clock), SC3.EXE 0x27A90-0x27AFF: widget6_reset, widget6_add_n. */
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

void widget6_reset(void)
{
    memset(dat_0e56f8, 0, 0x16);
}

int widget6_add_n(struct widget6 *w, int n)
{
    int first, i;

    first = dat_0b3358;
    if (!w)
        return -1;
    for (i = 0; i < n && dat_0b3358 < 1; i++)
        widget6_add_one(&w[i]);
    if (i < n)
        return -1;
    return first;
}
