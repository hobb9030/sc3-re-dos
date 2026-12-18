/* GUI widgets of kind 4 (bars), SC3.EXE 0x26D90-0x26E4F: widget4_reset, widget4_remove_all,
   widget4_remove_n, widget4_add_n. */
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

void widget4_reset(void)
{
    memset(dat_0e3748, 0, 0x1068);
}

void widget4_remove_all(void)
{
    widget4_remove_n(dat_0b3350);
}

void widget4_remove_n(int n)
{
    int i;

    for (i = 0; i < n; i++)
        widget4_remove_last();
}

int widget4_add_n(struct widget4 *w, int n)
{
    char save;
    int first, i;

    save = gui_draw_enabled;
    gui_draw_enabled = 0;
    first = dat_0b3350;
    if (!w)
        return -1;
    for (i = 0; i < n && dat_0b3350 < 100; i++)
        widget4_add_one(&w[i]);
    if (i < n)
        return -1;
    gui_draw_enabled = save;
    return first;
}
