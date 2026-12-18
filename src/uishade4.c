/* SC3.EXE 0x15A50-0x15ADF: sub_015a50. */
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

void sub_015a50(int x, int y, int w, int h)
{
    unsigned char *p;
    unsigned char *c;
    int skip;
    int n;
    int t;

    mark_dirty_rows(y, y + h - 1);
    p = get_pixel_addr(x, y);
    skip = screen_pitch - w;
    while (h-- > 0) {
        n = w;
        while (n-- > 0) {
            c = &palette_lut[*p * 3];
            t = (unsigned char)(c[0] + c[1] + c[2]);
            *p++ = t < 9 ? 0 : t / 47 + 0x10;
        }
        p += skip;
    }
}
