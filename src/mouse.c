/* Mouse start-up, hooks and shutdown, SC3.EXE 0x67030-0x671EA (start of the
   mouse module; the cursor functions 0x67270-0x67B09 after them are not
   decompiled yet, the rest is in mousedrw.c). init_mouse was found by
   Tools/rebuild/permute.py (the order of the assignments of 1). The driver callback is far and
   __loadds, but its address is taken through a near prototype: a far function
   would give a segment relocation instead of `mov edx, cs`. */
#include "mouse.h"

void init_mouse(void)
{
    union REGS r;
    struct sprite a, b;

    if (mouse_ready)
        return;
    memset(&r, 0, sizeof(r));
    r.w.ax = 0;
    int386(0x33, &r, &r);
    if (r.w.ax != (unsigned short)0xFFFF) {
        restore_text_mode();
        printf(dat_0ac480);
        exit_game(0x12);
    }
    memset(&r, 0, sizeof(r));
    r.w.ax = 2;
    int386(0x33, &r, &r);
    if (ini_get_fallback(dat_0ac4a0, 0, 0, 0) == -1)
        install_mouse_hooks();
    a = sprite_init();
    cursor_bg = a;
    b = sprite_init();
    cursor_sprite = b;
    mouse_on = 0;
    cursor_hidden = 1;
    draw_depth = 0;
    draw_busy = 0;
    mouse_track = 1;
    mouse_ready = 1;
    atexit(mouse_shutdown);
}

void install_mouse_hooks(void)
{
    union REGS r;
    struct SREGS sr;
    void (__far *cb)();

    memset(&r, 0, sizeof(r));
    memset(&sr, 0, sizeof(sr));
    r.w.ax = 0xC;
    r.w.cx = 1;
    cb = (void (__far *)())mouse_event_callback;
    r.x.edx = FP_OFF(cb);
    sr.es = FP_SEG(cb);
    int386x(0x33, &r, &r, &sr);
    mouse_timer = AIL_register_timer(mouse_cursor_timer);
    if (mouse_timer != -1) {
        AIL_set_timer_frequency(mouse_timer, 60);
        AIL_start_timer(mouse_timer);
        mouse_timer_on = 1;
    }
}

void mouse_shutdown(void)
{
    union REGS r;

    disable_drawing();
    memset(&r, 0, sizeof(r));
    r.w.ax = 0;
    int386(0x33, &r, &r);
    if (mouse_timer != -1) {
        AIL_stop_timer(mouse_timer);
        AIL_release_timer_handle(mouse_timer);
        mouse_timer = -1;
    }
    mouse_timer_on = 0;
    mouse_ready = 0;
}
