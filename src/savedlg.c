/* Save and load dialogs, SC3.EXE 0x17170-0x171AF: a line of text centred on the screen. */
#include "savedlg.h"

int ui_draw_centered_text(int y, char *s)
{
    draw_text_shadowed(0xF, (0x27F - text_width(s)) / 2, y, s);
    return y + cursor_h;
}
