/* GUI widgets of kind 5, SC3.EXE 0x275B0-0x2760D: widget5_remove_last. */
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

void widget5_remove_last(void)
{
    int n;

    n = dat_0b3354 - 1;
    if (dat_0b3334 == (signed char)5 && n == dat_0b3338) {
        dat_0b3334 = -1;
        dat_0b3338 = -1;
        dat_0b333c = get_ticks();
    }
    memset(&dat_0e2820[n], 0, 0x22);
    dat_0b3354--;
}
