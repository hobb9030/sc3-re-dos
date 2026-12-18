/* Draw mode with an undo buffer, colour and pixels, SC3.EXE 0x6E150-0x6E37E (end
   of the drawing module). The switch blocks of put_pixel_noclip sit before
   put_pixel, which falls through into it: wcc386 puts a function that ends with a
   call right before the callee, so put_pixel_noclip comes first in the source.
   Draw modes: 0 copy, 1 and, 2 or, 3 xor, 0x7F replay the undo buffer. */
#include "draw.h"

int set_draw_mode(short mode)
{
    if (mode == 0x7F) {
        if (draw_undo == 0)
            mode = 0;
        else
            draw_undo_pos = 0;
    } else if (mode & (short)0x80) {
        if (draw_undo == 0)
            draw_undo = malloc(0x8C0);
        if (draw_undo) {
            memset(draw_undo, 0, 0x8C0);
            draw_undo_pos = 0;
        } else {
            mode &= ~0x80;
        }
    } else if (mode == 0x100) {
        if (draw_undo) {
            free(draw_undo);
            draw_undo = 0;
        }
        mode = 0;
    }
    draw_mode = mode;
    return 0;
}

short get_color(void)
{
    return draw_color;
}

int set_color(short c)
{
    draw_color = c;
    return 0;
}

short get_pixel(short x, short y)
{
    if (x < clip_left || x > clip_right || y < clip_top || y > clip_bottom)
        return 0;
    return *get_pixel_addr(x, y);
}

int put_pixel_noclip(short x, short y, short c)
{
    unsigned char *p;

    p = get_pixel_addr(x, y);
    if (draw_mode & (short)0x80)
        draw_undo[draw_undo_pos++] = *p;
    switch (draw_mode & ~0x80) {
    case 0:
        *p = c;
        break;
    case 3:
        *p ^= c;
        break;
    case 1:
        *p &= c;
        break;
    case 2:
        *p |= c;
        break;
    case 0x7F:
        *p = draw_undo[draw_undo_pos++];
        break;
    }
    mark_dirty_rows(y, y);
    return 0;
}

int put_pixel(short x, short y, short c)
{
    if (x < clip_left || x > clip_right || y < clip_top || y > clip_bottom)
        return 0;
    return put_pixel_noclip(x, y, c);
}
