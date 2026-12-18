/* The game menu (interface mode 6), SC3.EXE 0x16040-0x1627F: confirm_exit_adventure,
   interface_menu_open, interface_menu_close, interface_menu_handler (its switch table sits before it,
   so the four stay in one file). */
#pragma pack(1)
struct ev {
    int type;
    int key;                        /* +0x04 */
    int f8;                         /* +0x08: the button of a widget event */
};
#pragma pack()

extern char dat_0a10bc[], dat_0a10d4[];
extern char dat_0aef88[];           /* the menu buttons */
extern unsigned char dat_0aef84;    /* the mode to go back to */

char ui_confirm_yes_no(char *text, char *title);
void draw_begin(void);
void draw_end(void);
void interface_enter_fullscreen(char full);
void interface_leave_fullscreen(void);
void *get_cached_picture(int id, int flag);
void draw_sprite(void *s);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
void widget1_add_n(void *w, int n);
char any_save_file_exists(void);
void widget1_set_flags(int w, int f, int on);
void gui_draw_all(void);
char interface_get_pending_mode(void);
void interface_set_pending_mode(char m);
void interface_set_mode(int m);
void clock_pause(void);
void clock_resume(void);
void gui_shutdown(void);
void interface_stop(void);
void gui_hover_reset(void);
void save_game_dialog(void);
char load_game_dialog(void);
void ui_volume_control(void);

char confirm_exit_adventure(void)
{
    return ui_confirm_yes_no(dat_0a10d4, dat_0a10bc);
}

void interface_menu_open(void)
{
    draw_begin();
    interface_enter_fullscreen(0);
    draw_sprite(get_cached_picture(0xDC0020, 1));
    set_color(0x1A);
    fill_rect(2, 0x259, 0xFB, 0x27C, 0x11E);
    widget1_add_n(dat_0aef88, 5);
    widget1_set_flags(1, 2, !any_save_file_exists());
    gui_draw_all();
    draw_end();
    dat_0aef84 = interface_get_pending_mode();
    clock_pause();
}

void interface_menu_close(void)
{
    gui_shutdown();
    interface_leave_fullscreen();
    clock_resume();
}

void interface_menu_handler(struct ev *e)
{
    switch (e->type) {
    case 0x80:
        interface_menu_open();
        break;
    case 0x100:
        interface_menu_close();
        break;
    case 1:
        if (e->key == 0x1B && confirm_exit_adventure())
            interface_stop();
        break;
    case 4:
        if (e->key == 2)
            interface_set_mode(dat_0aef84);
        break;
    case 0x2000:
        if (e->key != 3)
            break;
        switch (e->f8) {
        case 3:
            interface_set_mode(dat_0aef84);
            gui_hover_reset();
            break;
        case 0:
            draw_end();
            save_game_dialog();
            draw_begin();
            widget1_set_flags(1, 2, !any_save_file_exists());
            gui_hover_reset();
            break;
        case 1:
            draw_end();
            interface_set_pending_mode(dat_0aef84);
            if (load_game_dialog())
                interface_set_mode((unsigned char)interface_get_pending_mode());
            draw_begin();
            gui_hover_reset();
            break;
        case 2:
            draw_end();
            ui_volume_control();
            draw_begin();
            gui_hover_reset();
            break;
        case 4:
            if (confirm_exit_adventure())
                interface_stop();
        default:
            gui_hover_reset();
            break;
        }
        break;
    }
}
