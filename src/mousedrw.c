/* The mouse cursor around drawing, mouse position and buttons, SC3.EXE
   0x67B10-0x68146 (end of the mouse module): hiding the cursor before a draw
   that touches it (draw_begin_rect/draw_begin ... draw_end), warp, state, button
   presses, motion. */
#include "mouse.h"

int cursor_hide_and_save(void)
{
    if (!mouse_on)
        return 0;
    if (cursor_hidden)
        return 0;
    cursor_hidden = 1;
    if (mcursor_w) {
        draw_busy++;
        blit_clipped(0, &cursor_bg.surf, 0, 0, cursor_bg.surf.x, cursor_bg.surf.y,
                     cursor_bg.surf.x + cursor_bg.surf.w - 1, cursor_bg.surf.y + cursor_bg.surf.h - 1);
        draw_busy--;
    }
    return 1;
}

int cursor_hits_rect(short x, short y)
{
    if (hide_x1 != -1) {
        x -= cursor_hot_x;
        y -= cursor_hot_y;
        if (x >= hide_x1 && y >= hide_y1 && x <= hide_x2 && y <= hide_y2)
            return 1;
    }
    return 0;
}

short get_draw_depth(void)
{
    return draw_depth;
}

void draw_begin_rect(short x1, short y1, short x2, short y2)
{
    short t;

    if (!mouse_on)
        return;
    draw_busy++;
    if (x1 > x2) {
        t = x1;
        x1 = x2;
        x2 = t;
    }
    if (y1 > y2) {
        t = y1;
        y1 = y2;
        y2 = t;
    }
    x1 -= mcursor_w;
    y1 -= mcursor_h;
    if (x1 < 0)
        x1 = 0;
    if (y1 < 0)
        y1 = 0;
    if (x2 > 639)
        x2 = 639;
    if (y2 > 479)
        y2 = 479;
    hide_x1 = x1;
    hide_y1 = y1;
    hide_x2 = x2;
    hide_y2 = y2;
    if (!cursor_hidden && cursor_hits_rect(mcursor_x, mcursor_y))
        cursor_hide_and_save();
    draw_depth++;
    draw_busy--;
}

void draw_begin(void)
{
    if (!mouse_on)
        return;
    draw_busy++;
    cursor_hide_and_save();
    draw_depth++;
    draw_busy--;
}

void draw_end(void)
{
    if (!mouse_on) {
        present_screen_cursor();
        return;
    }
    if (draw_depth) {
        draw_busy++;
        hide_x1 = -1;
        if (--draw_depth == 0) {
            if (!cursor_hidden)
                cursor_hide_and_save();
            present_with_cursor();
        }
        draw_busy--;
    }
}

void mouse_warp(short x, short y)
{
    union REGS r;

    if (!mouse_on)
        return;
    draw_busy++;
    if (x < 0)
        x = 0;
    if (y < 0)
        y = 0;
    if (x > 639)
        x = 639;
    if (y > 479)
        y = 479;
    memset(&r, 0, sizeof(r));
    r.w.ax = 4;
    r.w.cx = x;
    r.w.dx = y;
    int386(0x33, &r, &r);
    mcursor_x = x;
    mouse_x = x;
    mcursor_y = y;
    mouse_y = y;
    if (!cursor_hidden) {
        cursor_hide_and_save();
        present_with_cursor();
    }
    draw_busy--;
}

int mouse_get_state(short *px, short *py)
{
    union REGS r;
    short buttons;
    short x, y;

    if (!mouse_on)
        return 0;
    draw_busy++;
    memset(&r, 0, sizeof(r));
    r.w.ax = 3;
    int386(0x33, &r, &r);
    buttons = r.x.ebx;
    if (mouse_track) {
        x = r.x.ecx;
        y = r.x.edx;
        if (x < 0)
            x = 0;
        if (y < 0)
            y = 0;
        if (x > 639)
            x = 639;
        if (y > 479)
            y = 479;
        mcursor_x = x;
        mouse_x = x;
        mcursor_y = y;
        mouse_y = y;
        if (!cursor_hidden) {
            cursor_hide_and_save();
            present_with_cursor();
        }
    } else {
        x = mcursor_x;
        y = mcursor_y;
    }
    if (px)
        *px = x;
    if (py)
        *py = y;
    draw_busy--;
    return buttons;
}

int mouse_buttons(void)
{
    return mouse_get_state(0, 0);
}

void mouse_wait_release(void)
{
    while (mouse_buttons())
        ;
}

void mouse_arm_button_wait(short b)
{
    union REGS r;

    if (!mouse_on)
        return;
    b = button_map[b & 7];
    memset(&r, 0, sizeof(r));
    r.w.ax = 5;
    r.w.bx = b;
    int386(0x33, &r, &r);
    button_deadline = get_ticks() + 300;
}

int mouse_poll_button_press(short b)
{
    union REGS r;
    short n;

    if (!mouse_on)
        return 0;
    n = 0;
    do {
        b = button_map[b & 7];
        memset(&r, 0, sizeof(r));
        r.w.ax = 5;
        r.w.bx = b;
        int386(0x33, &r, &r);
        n += r.x.ebx;
    } while (get_ticks() < button_deadline && n == 0);
    return n;
}

int mouse_moved(void)
{
    union REGS r;

    if (mouse_on && mouse_track) {
        memset(&r, 0, sizeof(r));
        r.w.ax = 0xB;
        int386(0x33, &r, &r);
        if (r.w.cx || r.w.dx)
            return 1;
    }
    return 0;
}

void mouse_motion_delta(short *dx, short *dy)
{
    union REGS r;

    if (!mouse_on || !mouse_track) {
        *dx = *dy = 0;
        return;
    }
    memset(&r, 0, sizeof(r));
    r.w.ax = 0xB;
    int386(0x33, &r, &r);
    *dx = r.x.ecx;
    *dy = r.x.edx;
}
