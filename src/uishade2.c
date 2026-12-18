/* Interface shading, SC3.EXE 0x153D0-0x154DF: sub_0153d0, sub_015450. */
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

void sub_0153d0(int x1, int x2, int y1, int y2)
{
    unsigned char *p;
    int w, skip, y, n;

    if (x1 >= 0x256 || y1 >= 0x1E0)
        return;
    if (x2 >= 0x256)
        x2 = 0x255;
    if (y2 > 0x1DF)
        y2 = 0x1DF;
    w = x2 - x1 + 1;
    p = get_pixel_addr(x1, y1);
    skip = screen_pitch - w;
    for (y = y1; y <= y2; y++) {
        n = w;
        while (n-- > 0) {
            *p = dat_0e0580[*p];
            p++;
        }
        p += skip;
    }
}

void sub_015450(int x1, int x2, int y1, int y2, int add)
{
    unsigned char *p;
    int w;
    int skip;
    int n;
    int y;

    if (x1 >= 0x256 || y1 >= 0x1E0)
        return;
    if (x2 >= 0x256)
        x2 = 0x255;
    if (y2 > 0x1DF)
        y2 = 0x1DF;
    w = x2 - x1 + 1;
    p = get_pixel_addr(x1, y1);
    skip = screen_pitch - w;
    for (y = y1; y <= y2; y++) {
        n = w;
        while (n-- > 0) {
            *p = dat_0e0580[*p] + add;
            p++;
        }
        p += skip;
    }
}
