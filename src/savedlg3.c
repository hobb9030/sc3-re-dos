/* Save and load dialogs, SC3.EXE 0x175C0-0x1769F: the dialog title and the screen under a list
   dialog - saved and restored. */
#include "savedlg.h"

void ui_draw_titled_dialog(char *title)
{
    int w;

    load_font(1);
    w = text_width(title) + 0x3D;
    ui_dialog_title_save = sprite_init();
    capture_rect(&ui_dialog_title_save, 0x3C, 0x1E, w, cursor_h + 0x1E);
    draw_text_shadowed(0xF, 0x3C, 0x1E, title);
    ui_dialog_screen_save = sprite_init();
    capture_rect(&ui_dialog_screen_save, 0, 0, 0x27F, 0x1DF);
}

void ui_erase_titled_dialog(void)
{
    draw_sprite(&ui_dialog_screen_save);
    sprite_free(&ui_dialog_screen_save);
    draw_sprite(&ui_dialog_title_save);
    sprite_free(&ui_dialog_title_save);
}
