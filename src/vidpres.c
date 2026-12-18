/* Presenting the screen page, SC3.EXE 0x6C4B0-0x6C5D6 (module of video.c). */
#include "video.h"

void present_screen(void)
{
    if (dat_0dc2fe && dat_0dc300)
        return;
    if (dirty_top > dirty_bottom)
        return;
    draw_busy++;
    switch (video_mode) {
    case 8:
        copy_page_to_screen_mode8(*screen_surface.pixels, row_offset, row_bank);
        break;
    case 0xB7:
        copy_page_to_screen_b7(*screen_surface.pixels);
        break;
    case 0xB8:
        copy_page_to_screen_b8(*screen_surface.pixels);
        break;
    case 0xB9:
        copy_page_to_screen_b9(*screen_surface.pixels, row_offset, row_bank);
        break;
    case 0x25:
        copy_page_to_vesa(*screen_surface.pixels, row_offset, row_bank);
        break;
    case 0x26:
        expand_page_to_24bit(*screen_surface.pixels, row_offset, row_bank);
        break;
    }
    dirty_top = 480;
    draw_busy--;
    dirty_bottom = 0;
}
