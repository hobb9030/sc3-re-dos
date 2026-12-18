/* GUI widget of kind 6 (the clock), SC3.EXE 0x27B00-0x27BCF: widget6_add_one (the count bumped
   as `dat_0b3358++`, as widget2_add_one). */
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

int widget6_add_one(struct widget6 *w)
{
    char save;
    int n;

    save = gui_draw_enabled;
    gui_draw_enabled = 0;
    n = dat_0b3358;
    if (!w)
        return -1;
    if (n == 1)
        return -1;
    dat_0b3358++;
    dat_0e56f8[n] = *w;
    if (gui_group_depth) {
        dat_0e56f8[n].x1 += gui_groups[gui_group_depth - 1].x;
        dat_0e56f8[n].y1 += gui_groups[gui_group_depth - 1].y;
        dat_0e56f8[n].x2 += gui_groups[gui_group_depth - 1].x;
        dat_0e56f8[n].y2 += gui_groups[gui_group_depth - 1].y;
    }
    gui_draw_enabled = save;
    return n;
}
