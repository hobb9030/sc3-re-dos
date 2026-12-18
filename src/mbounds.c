/* The mouse, SC3.EXE 0x674D0-0x6758F: set_mouse_bounds - the box of the cursor; the cursor is
   warped to its centre, stored back into x1/y1 (that fixes the registers of the parameters). */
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

void set_mouse_bounds(short x1, short y1, short x2, short y2)
{
    union REGS r;

    if (!mouse_on)
        return;
    memset(&r, 0, sizeof(r));
    r.w.ax = 7;
    r.w.cx = x1;
    r.w.dx = x2;
    int386(0x33, &r, &r);
    r.w.ax = 8;
    r.w.cx = y1;
    r.w.dx = y2;
    int386(0x33, &r, &r);
    hide_x1 = -1;
    x1 = (x1 + x2 + 1) / 2;
    y1 = (y1 + y2 + 1) / 2;
    mouse_warp(x1, y1);
}
