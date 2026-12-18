/* GUI widgets of kind 4 (bars), SC3.EXE 0x26E50-0x26EFF: widget4_add_one (the count bumped as
   `dat_0b3350++`, as widget2_add_one). */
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

int widget4_add_one(struct widget4 *w)
{
    int n;

    n = dat_0b3350;
    if (!w)
        return -1;
    if (n == 100)
        return -1;
    dat_0b3350++;
    dat_0e3748[n] = *w;
    if (gui_group_depth) {
        dat_0e3748[n].x1 += gui_groups[gui_group_depth - 1].x;
        dat_0e3748[n].y1 += gui_groups[gui_group_depth - 1].y;
        dat_0e3748[n].x2 += gui_groups[gui_group_depth - 1].x;
        dat_0e3748[n].y2 += gui_groups[gui_group_depth - 1].y;
    }
    return n;
}
