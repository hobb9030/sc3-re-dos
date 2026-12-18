/* SC3.EXE 0x672C0-0x674CF: disable_drawing, mouse_event_callback, mouse_cursor_timer. */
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

void disable_drawing(void)
{
    cursor_hide_and_save();
    mouse_on = 0;
}

void mouse_event_callback(int x, int y)
{
    if (x < 0)
        x = 0;
    if (y < 0)
        y = 0;
    if (x > 639)
        x = 639;
    if (y > 479)
        y = 479;
    if (mouse_track) {
        mouse_x = x;
        mouse_y = y;
    }
}

void __cdecl mouse_cursor_timer(void)
{
    short x, y, x2, y2;
    int bank;
    struct surface *fr;

    if (!mouse_on)
        return;
    x = mouse_x;
    y = mouse_y;
    if (draw_busy > 0 || cursor_hidden || !mcursor_w)
        return;
    if (cursor_hits_rect(x, y) || cursor_hits_rect(mcursor_x, mcursor_y))
        return;
    draw_busy++;
    mcursor_x = x;
    mcursor_y = y;
    x -= cursor_hot_x;
    y -= cursor_hot_y;
    x2 = mcursor_w + x - 1;
    y2 = mcursor_h + y - 1;
    blit_clipped(0, &cursor_bg.surf, 0, 0, cursor_bg.surf.x, cursor_bg.surf.y,
                 cursor_bg.surf.x + cursor_bg.surf.w - 1, cursor_bg.surf.y + cursor_bg.surf.h - 1);
    blit_raw(x, y, x2, y2, &cursor_bg.surf, 0, 0);
    cursor_bg.surf.x = x;
    cursor_bg.surf.y = y;
    fr = next_sprite_frame(&cursor_sprite);
    blit_clipped(4, fr, 0, 0, x, y, x2, y2);
    bank = set_video_bank(0);
    present_screen_cursor();
    set_video_bank(bank);
    draw_busy--;
}
