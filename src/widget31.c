/* GUI widgets of kind 3 (scroll bars), SC3.EXE 0x26240-0x2630F: widget3_add_one (the count
   bumped as `dat_0b334c++`, as widget2_add_one). */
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

int widget3_add_one(struct widget3 *w)
{
    char save;
    int n;

    save = gui_draw_enabled;
    gui_draw_enabled = 0;
    n = dat_0b334c;
    if (!w)
        return -1;
    if (n == 20)
        return -1;
    dat_0b334c++;
    dat_0e5400[n] = *w;
    if (gui_group_depth) {
        dat_0e5400[n].x1 += gui_groups[gui_group_depth - 1].x;
        dat_0e5400[n].y1 += gui_groups[gui_group_depth - 1].y;
        dat_0e5400[n].x2 += gui_groups[gui_group_depth - 1].x;
        dat_0e5400[n].y2 += gui_groups[gui_group_depth - 1].y;
    }
    gui_draw_enabled = save;
    return n;
}
