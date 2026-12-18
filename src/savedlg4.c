/* Save and load dialogs, SC3.EXE 0x17C30-0x17F5F: freeing the list of save files, whether any
   exists, the save and load game menus (a file holds a 0x50-byte header with its name, a new
   save is named by the game clock), the header chunk of a saved game. */
#include "savedlg.h"

void free_save_file_list(struct save_entry *list)
{
    unsigned k;

    if (list) {
        k = 0;
        do {
            if (list[k].name)
                free(list[k].name);
        } while (++k < 1001);
        free(list);
    }
}

char any_save_file_exists(void)
{
    struct find_t f;

    set_save_dir(save_dir_name);
    return _dos_findfirst(save_file_find_first(), 0, &f) == 0;
}

void save_game_dialog(void)
{
    struct save_entry *list;
    int sel;

    draw_begin();
    interface_enter_fullscreen(0);
    ui_draw_titled_dialog(dat_0a5d38);
    draw_end();
    set_save_dir(save_dir_name);
    list = enum_save_files(1, 0x50);
    sel = ui_select_from_list(list);
    if (sel >= 0) {
        save_header = malloc(0x50);
        memset(save_header, 0, 0x50);
        if (sel == 0) {
            strcpy(save_header, clock_format());
            strcat(save_header, dat_0a5d44);
        } else
            strcpy(save_header, list[sel].name);
        if (sel == 0 || ui_confirm_yes_no(dat_0a5d48, save_header))
            if (ui_input_name_dialog(save_header, 0x50))
                save_game(save_file_name(list[sel].n));
        free(save_header);
        save_header = 0;
    }
    free_save_file_list(list);
    ui_erase_titled_dialog();
    interface_leave_fullscreen();
}

char load_game_dialog(void)
{
    struct save_entry *list;
    int sel;

    draw_begin();
    interface_enter_fullscreen(0);
    ui_draw_titled_dialog(dat_0a5d68);
    draw_end();
    set_save_dir(save_dir_name);
    list = enum_save_files(0, 0x50);
    sel = ui_select_from_list(list);
    ui_erase_titled_dialog();
    if (sel >= 0) {
        save_header = malloc(0x50);
        memset(save_header, 0, 0x50);
        strcpy(save_header, list[sel].name);
        if (ui_confirm_yes_no(dat_0a5d74, save_header))
            load_game(save_file_name(list[sel].n));
        else
            sel = -1;
        free(save_header);
        save_header = 0;
    }
    free_save_file_list(list);
    interface_leave_fullscreen();
    return sel >= 0;
}

void save_chunk_header(void)
{
    if (save_header)
        save_write_raw(save_header, 0x50);
}

void load_chunk_header(void)
{
    if (save_header)
        load_read_raw(save_header, 0x50);
}
