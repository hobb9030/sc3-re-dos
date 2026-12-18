/* GUI widgets of kind 5 (labels), SC3.EXE 0x274D0-0x275AF: adding one label (found by permute.py). */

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

int widget5_add_one(struct widget5 *w)
{
    char save;
    int n;

    save = gui_draw_enabled;
    gui_draw_enabled = 0;
    n = dat_0b3354;
    if (!w)
        return -1;
    if (n == 100)
        return -1;
    dat_0b3354 = n; dat_0b3354 += 1;
    dat_0e2820[n] = *w;
    if (gui_group_depth) {
        dat_0e2820[n].x1 += gui_groups[gui_group_depth - 1].x;
        dat_0e2820[n].y1 += gui_groups[gui_group_depth - 1].y;
        dat_0e2820[n].x2 += gui_groups[gui_group_depth - 1].x;
        dat_0e2820[n].y2 += gui_groups[gui_group_depth - 1].y;
    }
    gui_draw_enabled = save;
    return n;
}
