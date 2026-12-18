/* GUI widget of kind 6, SC3.EXE 0x27BD0-0x27C27: widget6_remove_last. */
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

void widget6_remove_last(void)
{
    int n;

    n = dat_0b3358 - 1;
    if (dat_0b3334 == (signed char)6 && n == dat_0b3338) {
        dat_0b3334 = -1;
        dat_0b3338 = -1;
        dat_0b333c = get_ticks();
    }
    memset(&dat_0e56f8[n], 0, 0x16);
    dat_0b3358--;
}
