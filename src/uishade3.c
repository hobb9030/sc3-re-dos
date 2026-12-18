/* Interface shading, SC3.EXE 0x15AE0-0x15B9F: sub_015ae0, sub_015b10, sub_015b40, sub_015b60.
   */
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

char sub_015ae0(struct point p, int x1, int y1, int x2, int y2)
{
    if (p.x >= x1 && p.x <= x2 && p.y >= y1 && p.y <= y2)
        return 1;
    return 0;
}

void sub_015b10(int x, int y, int color, char *s)
{
    set_text_pos(x, y);
    set_text_colors(color, -1);
    set_text_outline_color(-1);
    draw_text(s);
}

void sub_015b40(int n)
{
    char buf[100];

    sub_06e406(n, buf, 10);
    draw_text(buf);
}

void sub_015b60(int n, int x, int y)
{
    char buf[100];

    sub_06e406(n, buf, 10);
    set_text_pos(x - text_width(buf), y);
    draw_text(buf);
}
