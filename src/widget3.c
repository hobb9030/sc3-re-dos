/* GUI widgets of kind 3 (scroll bars), SC3.EXE 0x261A0-0x2623F: widget3_reset,
   widget3_remove_all, widget3_remove_n, widget3_add_n. */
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

void widget3_reset(void)
{
    memset(dat_0e5400, 0, 0x2F8);
}

void widget3_remove_all(void)
{
    widget3_remove_n(dat_0b334c);
}

void widget3_remove_n(int n)
{
    int i;

    for (i = 0; i < n; i++)
        widget3_remove_last();
}

int widget3_add_n(struct widget3 *w, int n)
{
    int first, i;

    first = dat_0b334c;
    if (!w)
        return -1;
    for (i = 0; i < n && dat_0b334c < 20; i++)
        widget3_add_one(&w[i]);
    return first;
}
