/* Interface shading, drafts: sub_015040 (0x15040), sub_015360 (0x15360), sub_015a50 (0x15A50).
   Rewrite round, 24.11: sub_015040 stays at 41 lines. The original keeps mid in edi and spills
   hi to [esp+4] (hi is in eax while clamped), i in ecx and i*3 in esi, and loads the three
   palette bytes before adding (ebx free); ours spills mid and keeps hi in edi. By the weights
   hi has more uses than mid, so no declaration order helps (search.py --decls 1050 orders: no
   change). Tried: the sum in other orders, `g /= 3; g /= 4`, `t = g * level`, mid/lo/hi inline
   in the loop, k inline, the clamps as ?: (worse).
   sub_015a50 matches (near round, 24.11; only the alignment filler at the end of this file
   differs): x and y are int parameters (the callers in iface.c/ifkeys.c already say so; the
   spilled int x then sits below the idiv constant's temp), the brightness one int
   `t = (unsigned char)(c[0] + c[1] + c[2])` (byte adds, then one zero-extension). */

#pragma pack(1)
struct point {
    short x, y;
};
#pragma pack()

extern unsigned char palette_lut[768];
extern short screen_pitch;
extern int dat_0aef64;                  /* the step and the level the tables were made for */
extern unsigned char dat_0aef68;
extern unsigned char dat_0e0580[256];   /* grey */
extern unsigned char dat_0e0680[256];   /* grey at the level */
extern unsigned char dat_0e0780[256];   /* darker */
extern unsigned char dat_0e0880[256];   /* lighter */

unsigned char *get_pixel_addr(short x, short y);
void mark_dirty_rows(short y1, short y2);
int put_pixel(short x, short y, short c);
char *sub_06e406(unsigned value, char *buf, unsigned radix);    /* utoa */
void set_text_pos(int x, int y);
void set_text_colors(int fg, int bg);
int set_text_outline_color(int c);
void draw_text(char *s);
int text_width(char *s);

void sub_015040(int level, int step)
{
    int lo;
    int hi;
    int mid;
    int k;
    int g;
    int t;
    int i;

    if (dat_0aef64 == step && dat_0aef68 == level)
        return;
    lo = step - 1;
    if (lo < 0)
        lo = 0;
    hi = step + 4;
    if (hi > 15)
        hi = 15;
    k = 10 - level;
    mid = step * k;
    lo *= k;
    hi *= k;
    for (i = 0; i < 255; i++) {
        g = (palette_lut[i * 3 + 2] + (palette_lut[i * 3 + 1] + palette_lut[i * 3])) / 3 / 4;
        t = level * g;
        dat_0e0680[i] = (t + mid) / 10 + 0x10;
        dat_0e0880[i] = (t + lo) / 10 + 0x10;
        dat_0e0780[i] = (hi + t) / 10 + 0x10;
    }
    dat_0aef64 = step;
    dat_0aef68 = level;
}

void sub_015360(void)
{
    int i;

    for (i = 0; i < 255; i++)
        dat_0e0580[i] = (palette_lut[i * 3 + 2] + (palette_lut[i * 3 + 1] + palette_lut[i * 3])) / 3 / 4 + 0x10;
}
