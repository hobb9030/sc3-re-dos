/* SC3.EXE 0x67820-0x6795F: cursor_cache_free, cursor_cache_get, set_cursor_sprite. */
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

void cursor_cache_free(unsigned short id)
{
    int i;

    for (i = 0; i < 16; i++)
        if (cursor_cache[i].id == id) {
            sprite_free(&cursor_cache[i]);
            return;
        }
}

char cursor_cache_get(unsigned short id, short count)
{
    int i;

    for (i = 0; i < 16; i++)
        if (cursor_cache[i].id == id) {
            cursor_sprite = cursor_cache[i];
            return 1;
        }
    return cursor_cache_load(id, count);
}

void set_cursor_sprite(unsigned short id, short count, short hx, short hy)
{
    int keep;

    if (!mouse_on || id == cursor_sprite.id)
        return;
    draw_begin();
    keep = sprite_set_keep_packed(0);
    if (cursor_cache_get(id, count)) {
        cursor_hot_x = hx;
        cursor_hot_y = hy;
        mcursor_w = cursor_sprite.frames->w;
        mcursor_h = cursor_sprite.frames->h;
        sprite_free(&cursor_bg);
        capture_rect(&cursor_bg, 0, 0, mcursor_w - 1, mcursor_h - 1);
    } else
        set_cursor_arrow();
    sprite_set_keep_packed(keep);
    draw_end();
}
