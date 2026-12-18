/* Text cursor, SC3.EXE 0x68EC0-0x68F10: the end of the text module (see font.h). */
#include "font.h"

void text_cursor_invert(void)
{
    xor_rect(text_x, text_y, cursor_w, cursor_h, 15);
}

int text_cursor_set_visible(int v)
{
    int old = cursor_visible;

    if (old != v)
        text_cursor_invert();
    cursor_visible = v;
    return old;
}
