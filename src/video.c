/* Video, SC3.EXE 0x6BDC0-0x6C310: video modes, the 640x480 screen page and its
   dirty rows, mouse cursor surfaces. The module goes on in vidpres.c, vidsurf.c,
   vidblit.c and wip/vidwip.c. */
#include "video.h"

void video_shutdown_hook(void)
{
    free_mix_table();
    sub_07cfe8();
    release_surface_pixels(&screen_surface);
}

void video_init(void)
{
    if (screen_surface.pixels == 0) {
        create_surface(&screen_surface, 0, 0, 640, 480);
        bind_primary_surface();
        sub_07cf80();
        atexit(video_shutdown_hook);
    }
}

void set_video_mode(unsigned short mode)
{
    union REGS r;
    short i;
    unsigned o;

    video_init();
    clear_palette();
    video_mode = mode;
    switch (mode) {
    case 0:
        r.w.ax = 3;
        int386(0x10, &r, &r);
        break;
    case 8:
        r.w.ax = 0x13;
        int386(0x10, &r, &r);
        r.w.ax = 0xF00;
        int386(0x10, &r, &r);
        if (r.h.al != 0x13)
            printf(dat_0acae8);
        for (i = 0; i <= 200; i++) {
            row_offset[i] = (unsigned short)(i * 48) / 20;
            row_bank[i] = i % 5;
        }
        sub_06e910(0);
        break;
    case 0xB7:
        set_vga_mode_b7();
        sub_06e910(0);
        break;
    case 0xB8:
        set_vga_mode_b8();
        sub_06e910(0);
        break;
    case 0xB9:
        set_vga_mode_b9();
        sub_06e910(0);
        for (i = 0; i <= 400; i++) {
            row_offset[i] = (unsigned short)(i * 48) / 40;
            row_bank[i] = i % 5;
        }
        break;
    case 0x25:
        if (!vesa_set_mode(0x101)) {
            printf(dat_0acb30);
            exit_game(0x11);
        }
        for (i = 0; i < 480; i++) {
            o = i * 640;
            row_offset[i] = o;
            row_bank[i] = o >> 16;
        }
        set_video_bank(0);
        break;
    case 0x26:
        if (!vesa_set_mode(0x112)) {
            printf(dat_0acc40);
            exit_game(0x11);
        }
        for (i = 0; i < 480; i++) {
            row_offset[i] = (unsigned)(i * 1920) % 0xFFFF;
            row_bank[i] = (unsigned)(i * 1920) / 0xFFFF;
        }
        set_video_bank(0);
        break;
    }
    dirty_top = 480;
    dirty_bottom = 0;
}

unsigned char *get_pixel_addr(short x, short y)
{
    return *draw_surface->pixels + x + y * draw_surface->w;
}

void set_draw_surface(struct surface *s)
{
    draw_surface = s;
    screen_pitch = s->w;
}

void bind_primary_surface(void)
{
    draw_surface = &screen_surface;
    screen_pitch = 640;
}

int cursor_add(struct surface *s)
{
    int i;

    i = 0;
    while (i < 1) {
        if (cursor_src[i] == 0)
            break;
        i++;
    }
    cursor_set(i, s);
    cursor_hide(i);
    return i;
}

void cursor_hide(int i)
{
    mark_dirty_rows(cursor_src[i]->y, cursor_src[i]->y + cursor_src[i]->h - 1);
    cursor_shown[i] = 0;
}

void cursor_show(int i, struct surface *s)
{
    cursor_src[i] = s;
    cursor_shown[i] = 1;
}

void cursor_set(int i, struct surface *s)
{
    if (cursor_save[i].pixels)
        release_surface_pixels(&cursor_save[i]);
    if (s && s->w && s->h) {
        create_surface(&cursor_save[i], s->x, s->y, s->w, s->h);
        mem_set_owner(cursor_save[i].pixels, 0x15);
        cursor_shown[i] = 1;
    } else {
        cursor_shown[i] = 0;
    }
    cursor_src[i] = s;
}

void cursor_remove(int i)
{
    cursor_set(i, 0);
}

int set_video_bank(int bank)
{
    int old;

    draw_busy++;
    old = video_bank;
    if (bank < 0)
        bank = old + 1;
    else if (bank == old)
        goto done;
    video_bank = bank;
    vesa_set_bank(bank);
done:
    draw_busy--;
    return old;
}

void mark_dirty_rows(short y1, short y2)
{
    short t;

    if (y1 > y2) {
        t = y1;
        y1 = y2;
        y2 = t;
    }
    if (y1 < 0)
        dirty_top = 0;
    else if (y1 < dirty_top)
        dirty_top = y1;
    if (y2 > 479)
        dirty_bottom = 479;
    else if (y2 > dirty_bottom)
        dirty_bottom = y2;
}

void mark_dirty_rows_merge(short y1, short y2)
{
    short t;

    if (y1 > y2) {
        t = y1;
        y1 = y2;
        y2 = t;
    }
    if (y1 < dirty_bottom && y1 > dirty_top && y2 >= dirty_bottom)
        dirty_bottom = y1;
    if (y1 <= dirty_top && y2 > dirty_top && y2 < dirty_bottom)
        dirty_top = y2;
}
