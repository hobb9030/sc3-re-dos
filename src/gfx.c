/* Graphics helpers, SC3.EXE 0x62C30-0x62FBB: video mode, palette and fades.
   The rest of the module (rectangles, bevelled boxes, circles) is in
   gfxrect.c. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

extern int graphics_mode;
extern int palette_black;               /* palette is all black (faded out) */
extern unsigned char *(*palette_filter)(unsigned char *pal, int first, int last);
extern int box_face, box_light, box_depth, box_shadow, box_shade;
extern int palette_fade_step;
extern unsigned char palette_lut[768];
extern short screen_pitch;
extern int text_bg;
extern char dat_0abcc0[];

void reset_palette_fade_queue(void);
void exit_game(int code);
void set_video_mode(short mode);
void set_clip_rect(short x1, short y1, short x2, short y2);
void set_color(short c);
void disable_drawing(void);
void sub_078740(void);
void build_palette_mix_tables(unsigned char *pal);
void mark_dirty_rows(short y1, short y2);
void scroll_rect(short x1, short y1, short x2, short y2, short dx, short dy);
void fill_rect_engine(int x1, int y1, int x2, int y2, int mode);
unsigned char *get_pixel_addr(short x, short y);
void move_to(short x, short y);
void line_to(short x, short y);
void draw_line(short x1, short y1, short x2, short y2);
void put_pixel(short x, short y, short c);

void reset_clip_rect(void);

void set_graphics_mode(int mode)
{
    short m;

    if (mode == graphics_mode)
        return;
    reset_palette_fade_queue();
    graphics_mode = mode;
    switch (mode) {
    case 3:
        m = 8;
        break;
    case 6:
        m = 0xB7;
        break;
    case 7:
        m = 0xB8;
        break;
    case 8:
        m = 0xB9;
        break;
    case 5:
        m = 0x25;
        break;
    default:
        fprintf(stderr, dat_0abcc0, mode);
        exit_game(1);
    }
    set_video_mode(m);
    reset_clip_rect();
    set_color(15);
}

void restore_text_mode(void)
{
    if (graphics_mode) {
        disable_drawing();
        graphics_mode = 0;
        set_video_mode(0);
    }
}

void reset_clip_rect(void)
{
    set_clip_rect(0, 0, 0x27F, 0x1DF);
}

void set_clip_rect_wh(short x, short y, short w, short h)
{
    set_clip_rect(x, y, x + w - 1, y + h - 1);
}

void set_palette_filter_hook(unsigned char *(*fn)(unsigned char *, int, int))
{
    palette_filter = fn;
}

void set_palette_range(unsigned char *pal, int first, int last)
{
    int i, n;

    if (first < 0)
        first = 0;
    if (last > 0xFF)
        last = 0xFF;
    sub_078740();
    if (palette_filter)
        pal = palette_filter(pal, first, last);
    build_palette_mix_tables(pal);
    outp(0x3C8, first);
    n = last - first + 1;
    for (i = 0; i < n; i++) {
        outp(0x3C9, *pal++);
        outp(0x3C9, *pal++);
        outp(0x3C9, *pal++);
    }
    palette_black = 0;
}

void set_palette(unsigned char *pal)
{
    set_palette_range(pal, 0, 0xFF);
}

void fade_in_palette(signed char *pal, int step)
{
    unsigned char tmp[0x300];
    int i, k;

    palette_fade_step = 0;
    for (k = 0; k <= 0x40; k += (short)step) {
        for (i = 0; i < 0x300; i++)
            tmp[i] = pal[i] * k / 64;
        set_palette(tmp);
    }
}

void fade_out_palette(signed char *pal, short step)
{
    unsigned char tmp[0x300];
    int i, k;

    if (palette_black)
        return;
    palette_fade_step = 0;
    for (k = 0x40; k >= 0; k -= step) {
        for (i = 0; i < 0x300; i++)
            tmp[i] = pal[i] * k / 0x40;
        set_palette(tmp);
    }
    memset(pal, 0, 0x300);
    set_palette(pal);
    palette_black = 1;
}

void clear_palette(void)
{
    int i;

    palette_fade_step = 0;
    outp(0x3C8, 0);
    for (i = 0; i < 0x100; i++) {
        outp(0x3C9, 0);
        outp(0x3C9, 0);
        outp(0x3C9, 0);
    }
}

void reset_palette_lut(void)
{
    palette_fade_step = 0;
    memset(palette_lut, 0, 0x300);
    set_palette(palette_lut);
    palette_black = 1;
}

void palette_init_grey(void)
{
    int i;

    for (i = 0; i < 0x30; i++)
        palette_lut[i] = i / 3 * 63 / 15;
    palette_lut[0x2FD] = 0x3F;
    palette_lut[0x2FE] = 0x3F;
    palette_lut[0x2FF] = 0x3F;
    set_palette(palette_lut);
}
