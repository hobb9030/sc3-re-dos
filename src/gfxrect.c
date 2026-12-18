/* Rectangles, bevelled boxes and circles, SC3.EXE 0x62FF0-0x6387F (end of the module of
   gfx.c, after fill_rect in fillrect.c): scroll_rect_up, set_box_colors, reset_box_colors,
   draw_box_ex, draw_box, replace_color_rect, xor_rect, draw_circle. One file because
   xor_rect ends in the epilogue of scroll_rect_up (0x63060).
   - all parameters int: fill_rect gets x1..y2 without movsx, `test ah` on the byte of an int
     (short parameters reorder the argument evaluation);
   - draw_box_ex: the recolouring part is the THEN block of `if (flags & 0x10) {...} else
     {frame}`; hi[] declared before lo[]. Its code matched long before its stack slots: the
     parameters x1/x2 have equal use counts, so their slots come from the unstable Shell sorts
     of wcc386 over all temporaries (Tools/rebuild/SLOTS.md). `unsigned y2` together with the
     order `i, h, n, w, w1, skip` is what gives the original slots (int y2, all parameters
     unsigned, or w declared second: x1 and x2 swapped); y2 is never compared, so the type
     changes nothing else (found by build/v/ss3/anneal2.py, 04.12);
   - replace_color_rect: int x, y, from, to; `*p == (unsigned char)from`;
   - draw_circle: int color/pixel, `d = d + 4 * x + 6` (not `+=`) and the dead stores
     `x = y = 0` of the original. */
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
int fill_rect_engine(short x1, short y1, short x2, short y2, short flags);
unsigned char *get_pixel_addr(short x, short y);
void move_to(short x, short y);
void line_to(short x, short y);
void draw_line(short x1, short y1, short x2, short y2);
void put_pixel(short x, short y, short c);

void scroll_rect_up(int dy, int x1, int y1, int x2, int y2)
{
    mark_dirty_rows(y1, y2);
    scroll_rect(x1, y1 + dy, x2, y2, x1, y1);
    set_color(text_bg < 0 ? 0 : text_bg);
    fill_rect_engine(x1, y2 - dy, x2, y2, 2);
}

void set_box_colors(int face, int light, int depth, int shadow, int shade)
{
    box_face = face;
    box_light = light;
    box_depth = abs(depth);
    box_shadow = shadow;
    box_shade = shade;
}

void reset_box_colors(void)
{
    box_face = 10;
    box_light = 4;
    box_depth = 3;
    box_shadow = 0x11;
    box_shade = 0x1F;
}

/* flags: 1 dark border, 2 dark outline, 4 raised, 8 sunk, 0x10 recolour the
   inside, 0x20 fill with box_face */
void draw_box_ex(int x1, int y1, int x2, unsigned y2, int flags)
{
    unsigned char hi[0x100], lo[0x100];
    unsigned short i, h, n, w, w1, skip;
    unsigned char *p, *top, *bottom;

    if ((flags & 0x20) || (flags & 4) && !(flags & 0x10)) {
        set_color(box_face);
        fill_rect(2, x1, y1, x2, y2);
    }
    if (flags & 0x10) {
        for (i = 0; i < 0x100; i++) {
            hi[i] = i;
            lo[i] = i;
        }
        for (i = box_shadow; i < box_shade - box_light; i++)
            hi[i] = i + box_light;
        for (i = box_shade - box_light; i < box_shade; i++)
            hi[i] = box_shade;
        for (i = box_shadow; i < box_shadow + box_depth; i++)
            lo[i] = box_shadow;
        for (i = box_shadow + box_depth; i < box_shade; i++)
            lo[i] = i - box_depth;
        if (flags & 4) {
            top = hi;
            bottom = lo;
        } else {
            top = lo;
            bottom = hi;
        }
        w = x2 - x1 + 1;
        h = y2 - y1 + 1;
        p = get_pixel_addr(x1, y1);
        n = w;
        while (n--) {
            *p = top[*p];
            p++;
        }
        p += screen_pitch - w;
        w1 = w - 1;
        skip = screen_pitch - w1;
        h--;
        while (h-- > 1) {
            *p = top[*p];
            p += w1;
            *p = bottom[*p];
            p += skip;
        }
        n = w;
        while (n--) {
            *p = bottom[*p];
            p++;
        }
    } else {
        set_color(0);
        if (flags & 2) {
            move_to(x1, y1 - 1);
            line_to(x2, y1 - 1);
            move_to(x1, y2 + 1);
            line_to(x2, y2 + 1);
            move_to(x1 - 1, y1);
            line_to(x1 - 1, y2);
            move_to(x2 + 1, y1);
            line_to(x2 + 1, y2);
        } else if (flags & 1)
            fill_rect(1, x1 - 1, y1 - 1, x2 + 1, y2 + 1);
        if (flags & 4) {
            set_color(15);
            move_to(x1, y2);
            line_to(x1, y1);
            line_to(x2, y1);
            set_color(6);
            move_to(x1 + 1, y2);
            line_to(x2, y2);
            line_to(x2, y1 + 1);
        } else if (flags & 8) {
            set_color(6);
            move_to(x1, y2);
            line_to(x1, y1);
            line_to(x2, y1);
            set_color(15);
            move_to(x1 + 1, y2);
            line_to(x2, y2);
            line_to(x2, y1 + 1);
        }
    }
}

void draw_box(int x1, int y1, int x2, int y2, int flags)
{
    mark_dirty_rows(y1 - 1, y2 + 1);
    if (flags & 4) {
        draw_box_ex(x1, y1, x2, y2, flags);
        draw_box_ex(x1 + 1, y1 + 1, x2 - 1, y2 - 1, flags);
    } else {
        draw_box_ex(x1, y1, x2, y2, flags);
        draw_box_ex(x1 - 1, y1 - 1, x2 + 1, y2 + 1, flags);
    }
}

void replace_color_rect(int x, int y, int w, int h, int from, int to)
{
    int skip, n;
    unsigned char *p;

    mark_dirty_rows(y, y + h - 1);
    p = get_pixel_addr(x, y);
    skip = screen_pitch - w;
    while (h-- > 0) {
        n = w;
        while (n-- > 0) {
            if (*p == (unsigned char)from)
                *p = to;
            p++;
        }
        p += skip;
    }
}

void xor_rect(short x, short y, int w, int h, int v)
{
    unsigned char *p;
    int skip, n;

    mark_dirty_rows(y, y + h - 1);
    p = get_pixel_addr(x, y);
    skip = screen_pitch - w;
    while (h-- > 0) {
        n = w;
        while (n-- > 0)
            *p++ ^= v;
        p += skip;
    }
}

void draw_circle(int mode, int cx, int cy, int r, int color, int pixel)
{
    int x, y, d;

    x = y = 0;
    y = r;
    d = 3 - 2 * r;
    set_color(color);
    for (x = 0; x <= y; x++) {
        if (mode == 2) {
            draw_line(cx + x, cy + y, cx + x, cy - y);
            draw_line(cx - x, cy + y, cx - x, cy - y);
            draw_line(cx + y, cy + x, cx + y, cy - x);
            draw_line(cx - y, cy + x, cx - y, cy - x);
        }
        put_pixel(cx + x, cy + y, pixel);
        put_pixel(cx + x, cy - y, pixel);
        put_pixel(cx - x, cy + y, pixel);
        put_pixel(cx - x, cy - y, pixel);
        put_pixel(cx + y, cy + x, pixel);
        put_pixel(cx + y, cy - x, pixel);
        put_pixel(cx - y, cy + x, pixel);
        put_pixel(cx - y, cy - x, pixel);
        if (d < 0)
            d = d + 4 * x + 6;
        else {
            d = d + 4 * (x - y) + 10;
            y--;
        }
    }
}
