/* SC3.EXE 0x67590-0x6775F: mouse_bounds_fullscreen, hide_mouse_cursor, set_cursor_arrow,
   set_cursor_shape3, set_cursor_shape4, set_mouse_cursor. */
#define MOUSECUR_C
#include "mouse.h"

#pragma aux mouse_event_callback far loadds parm [ecx] [edx];
void mouse_event_callback(int x, int y);

extern unsigned *cursor_image_arrow, *cursor_image3, *cursor_image4;
extern struct sprite cursor_cache[16];

void blit_raw(short x1, short y1, short x2, short y2, struct surface *s, short sx, short sy);
void blit_clipped(int mode, struct surface *s, short sx, short sy, short x1, short y1, short x2, short y2);
struct surface *next_sprite_frame(struct sprite *s);
int  int386(int n, union REGS *in, union REGS *out);
void mouse_warp(short x, short y);
int  sprite_set_keep_packed(int keep);
int  load_sprite_sequence(struct sprite *s, unsigned id, int count, int repeat);
int  capture_rect(struct sprite *s, int x1, int y1, int x2, int y2);
void draw_begin(void);
void draw_end(void);
void mem_free(void *handle);

void mouse_bounds_fullscreen(void);
void hide_mouse_cursor(void);
void set_mouse_cursor(unsigned short id, unsigned *img, short hx, short hy, short w, short h);
void set_cursor_arrow(void);

void mouse_bounds_fullscreen(void)
{
    if (mouse_on)
        set_mouse_bounds(0, 0, 639, 479);
}

void hide_mouse_cursor(void)
{
    set_mouse_cursor(1, 0, 0, 0, 0, 0);
}

void set_cursor_arrow(void)
{
    set_mouse_cursor(2, (unsigned *)&cursor_image_arrow, 0, 0, 12, 16);
}

void set_cursor_shape3(void)
{
    set_mouse_cursor(3, (unsigned *)&cursor_image3, 0, 0, 15, 14);
}

void set_cursor_shape4(void)
{
    set_mouse_cursor(4, (unsigned *)&cursor_image4, 0, 0, 16, 13);
}

void set_mouse_cursor(unsigned short id, unsigned *img, short hx, short hy, short w, short h)
{
    if (!mouse_on || id == cursor_sprite.id)
        return;
    draw_begin();
    if (cursor_bg.used > 0)
        sprite_free(&cursor_bg);
    cursor_sprite = sprite_init();
    if (img && w && h) {
        capture_rect(&cursor_sprite, 0, 0, w - 1, h - 1);
        mem_free(cursor_sprite.surf.pixels);
        cursor_sprite.surf.pixels = (unsigned char **)img;
        capture_rect(&cursor_bg, 0, 0, w - 1, h - 1);
    } else {
        cursor_sprite.surf.pixels = 0;
        w = 0;
        h = 0;
    }
    cursor_sprite.id = id;
    cursor_hot_x = hx;
    cursor_hot_y = hy;
    mcursor_w = w;
    cursor_sprite.used = 0;
    mcursor_h = h;
    draw_end();
}
