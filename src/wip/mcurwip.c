/* Drafts of the mouse cursor (SC3.EXE 0x67270-0x67B09, see mouse.h):
   present_with_cursor (0x67290): in the original its body (0x67971-0x67B09) lies after
   set_mouse_track, without a prologue, and the entry jumps to it. Found (rewrite round, 24.11):
   this is what wcc386 does when present_with_cursor is DEFINED LAST in the file, after
   set_mouse_track, while enable_drawing (first in the file) calls it - the head (48 bytes)
   is emitted right after enable_drawing (which falls into it) and the body after the last
   function. Tested with one scratch file of the whole module in address order (this file's
   enable_drawing, then mousetmr.c, mbounds.c, mouseshp.c, curcache.c, mousecch.c, this file's
   set_mouse_track, present_with_cursor last): every other function matches and the head of
   present_with_cursor matches; the body differs in 34 lines (registers only). So to move,
   these files must become one file in that order. Measure the body as part of
   set_mouse_track (try.py FILE set_mouse_track --diff --exact).
   Behaviour fix: present_screen_cursor() is called also when mcursor_w == 0 (the je jumps to
   the call) - the old draft had it inside the if. The sprite frame is a local (the call comes
   before the pushes of blit_clipped).
   Left (registers): the original keeps draw_busy++ in ax and mcursor_w in dx, the constant 3
   of r.w.ax in ecx loaded before memset, and hot_x/hot_y/w/h in di/dx/bx/cx (ours si/di/dx/bx,
   y2 then recomputed from the slot), draw_busy-- in si (ours cx).
   Tried (rewrite round, 24.11): y2 before x2 (35); declaration orders x2,y2,x,y (34) and
   y2,x2,y,x (42); ++draw_busy / += 1; separate mx,my for the mouse block (top, inner block);
   r.x.ecx/edx; mcursor_w != 0; r declared last; int x2,y2 (47); int y2 (37); permute.py
   (8 rounds, scored on the body) - only a store-order swap. All 34 unless noted.
   Tried (wave 4, 24.11; measured on the one-file module build/v/w9/t_v_G.c): chained
   `draw_depth = cursor_hidden = 0`, draw_busy++ first/middle, int x/y (86), mcursor_x from
   mouse_x directly, `x = (mcursor_x = mouse_x) - hot_x` (50), x2 right after x (39),
   `mcursor_w + x - 1` (44), r.x.eax = 3 (47), --draw_busy - none below 34.
   set_mouse_bounds (0x674D0) matches when the centre is stored back into x1/y1 before
   mouse_warp (registers of the parameters follow); cursor_cache_load (0x67760) matches
   with &cursor_cache[i] written twice instead of a sprite pointer local. */
#define MOUSECUR_C
#include "../mouse.h"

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

void enable_drawing(void)
{
    mouse_on = 1;
    mouse_bounds_fullscreen();
    hide_mouse_cursor();
    present_with_cursor();
}

void set_mouse_track(short on)
{
    if (mouse_on)
        mouse_track = on;
}

int present_with_cursor(void)
{
    union REGS r;
    short x, y, x2, y2;
    struct surface *f;

    if (!mouse_on)
        return 0;
    if (!cursor_hidden)
        return 1;
    cursor_hidden = 0;
    draw_depth = 0;
    draw_busy++;
    if (mcursor_w) {
        if (!mouse_timer_on && mouse_track) {
            memset(&r, 0, sizeof(r));
            r.w.ax = 3;
            int386(0x33, &r, &r);
            x = r.w.cx;
            y = r.w.dx;
            if (x < 0)
                x = 0;
            if (y < 0)
                y = 0;
            if (x > 639)
                x = 639;
            if (y > 479)
                y = 479;
            mouse_x = x;
            mouse_y = y;
        }
        mcursor_x = mouse_x;
        mcursor_y = mouse_y;
        x = mcursor_x - cursor_hot_x;
        y = mcursor_y - cursor_hot_y;
        x2 = x + mcursor_w - 1;
        y2 = y + mcursor_h - 1;
        blit_raw(x, y, x2, y2, &cursor_bg.surf, 0, 0);
        cursor_bg.surf.x = x;
        cursor_bg.surf.y = y;
        f = next_sprite_frame(&cursor_sprite);
        blit_clipped(4, f, 0, 0, x, y, x2, y2);
    }
    present_screen_cursor();
    draw_busy--;
    return 0;
}
