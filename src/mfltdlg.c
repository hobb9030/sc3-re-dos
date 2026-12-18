/* HyperMelee fleet files, SC3.EXE 0x3CE70-0x3D131: loading the fleets of both sides from the
   first two files, whether the fleet directory holds any file, the save and load fleet dialogs
   (the save and load game dialogs of savedlg4.c with a 32-byte fleet name instead of the 0x50-byte
   header), the fleet name chunk of a fleet file. */
#include "savedlg.h"

extern char *fleet_dir_name;        /* "FLEET" */
extern char *fleet_name;            /* the name being saved or loaded, 32 bytes */
extern char dat_0a9138[];           /* "Save Fleet" */
extern char dat_0a9144[];           /* "Load Fleet" */

void draw_begin(void);
void draw_end(void);
int write_handle(int n, void *buf, int count);
int fleet_get_current_side(void);
void fleet_load_file(int side, char *name);
void fleet_save_file(int side, char *name);

void melee_fleets_load_both(void)
{
    set_save_dir(fleet_dir_name);
    fleet_load_file(0, save_file_name(0));
    fleet_load_file(1, save_file_name(1));
}

char fleet_dir_has_files(void)
{
    struct find_t f;

    set_save_dir(fleet_dir_name);
    return _dos_findfirst(save_file_find_first(), 0, &f) == 0;
}

void save_fleet_dialog(void)
{
    struct save_entry *list;
    int sel;

    draw_begin();
    ui_draw_titled_dialog(dat_0a9138);
    draw_end();
    set_save_dir(fleet_dir_name);
    list = enum_save_files(1, 0x20);
    sel = ui_select_from_list(list);
    if (sel >= 0) {
        fleet_name = malloc(0x20);
        memset(fleet_name, 0, 0x20);
        if (sel > 0)
            strcpy(fleet_name, list[sel].name);
        if (ui_input_name_dialog(fleet_name, 0x20))
            fleet_save_file(fleet_get_current_side(), save_file_name(list[sel].n));
        free(fleet_name);
        fleet_name = 0;
    }
    free_save_file_list(list);
    ui_erase_titled_dialog();
}

char load_fleet_dialog(void)
{
    struct save_entry *list;
    int sel;

    draw_begin();
    ui_draw_titled_dialog(dat_0a9144);
    draw_end();
    set_save_dir(fleet_dir_name);
    list = enum_save_files(0, 0x20);
    sel = ui_select_from_list(list);
    if (sel >= 0) {
        fleet_name = malloc(0x20);
        memset(fleet_name, 0, 0x20);
        strcpy(fleet_name, list[sel].name);
        fleet_load_file(fleet_get_current_side(), save_file_name(list[sel].n));
        free(fleet_name);
        fleet_name = 0;
    }
    free_save_file_list(list);
    ui_erase_titled_dialog();
    return sel >= 0;
}

void save_chunk_fleet_name(int fh)
{
    if (fleet_name)
        write_handle(fh, fleet_name, 0x20);
}

void load_chunk_fleet_name(int fh)
{
    char buf[0x20];

    memset(buf, 0, 0x20);
    read_handle(fh, buf, 0x20);
    if (fleet_name)
        memcpy(fleet_name, buf, 0x20);
}
