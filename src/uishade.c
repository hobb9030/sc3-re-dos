/* Interface shading, SC3.EXE 0x15170-0x1535F: sub_015170, sub_015210. */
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
void sub_015040(int level, int step);

void sub_015170(int x1, int x2, int y1, int y2, int level, int step)
{
    unsigned char *p;
    int w, skip, y, n;

    if (x1 >= 0x256 || y1 >= 0x1E0)
        return;
    sub_015040(level, step);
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
            *p = dat_0e0680[*p];
            p++;
        }
        p += skip;
    }
}

void sub_015210(int x1, int x2, int y1, int y2, int level, int step)
{
    int i;

    if (x1 > 0x256 || y1 > 0x1DF)
        return;
    if (y2 > 0x1DF)
        y2 = 0x1DF;
    if (x2 >= 0x256)
        x2 = 0x255;
    for (i = x1; i < x2; i++)
        put_pixel(i, y2, dat_0e0880[*get_pixel_addr(i, y2)]);
    for (i = y1; i < y2 + 1; i++)
        put_pixel(x2, i, dat_0e0880[*get_pixel_addr(x2, i)]);
    for (i = x1; i < x2; i++)
        put_pixel(i, y1, dat_0e0780[*get_pixel_addr(i, y1)]);
    for (i = y1; i < y2; i++)
        put_pixel(x1, i, dat_0e0780[*get_pixel_addr(x1, i)]);
}
