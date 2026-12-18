/* SC3.EXE 0x14B00-0x14CCF: sub_014b00. */
#pragma pack(1)
struct ev {                         /* an interface event, 0x14 bytes (ui_get_event) */
    int type;                       /* 1 key, 0x80 enter a mode, 0x100 leave it, 0x400 a frame,
                                       0x2000 a widget */
    unsigned key;                   /* +0x04 */
    int f8;
    short x, y;                     /* +0x0C: the mouse */
    int time;                       /* +0x10 */
};

struct point {
    short x, y;
};
#pragma pack()

extern char interface_running;
extern int dat_0aee90;              /* fullscreen depth */
extern int interface_depth;         /* modal screens open */
extern char interface_pending_mode;
extern char interface_mode;
extern char dat_0aee9a;             /* the mode after the current one leaves */
extern char dat_0aee9c[];           /* a widget shown in every mode */
extern char dat_0aeeb2;             /* the game speed slider is open */
extern char dat_0aeeb4[];           /* its widget group */
extern char dat_0aef00[];           /* its widgets */
extern int dat_0aef14, dat_0aef18, dat_0aef1c;
extern char dat_0b4858[];
extern unsigned char palette_lut[768];

void draw_begin(void);
void draw_end(void);
void reset_palette_lut(void);
int clear_screen(short color);
void poll_input_event(void);
void ui_post_event(int type, int arg);
char system_is_navigable(void);
char colony_actions_available(void);
char colony_is_player_active(void);
void system_view_sfx_update(void);
void clock_pause(void);
void clock_resume(void);
void mouse_get_state(int *x, int *y);
int get_ticks(void);
void sub_015a50(int x1, int y1, int x2, int y2);
void galaxy_map_handle_event(struct ev *e);
void system_view_handle_event(struct ev *e);
void orbit_view_handle_event(struct ev *e);
void colony_view_handle_event(struct ev *e);
void interface_menu_handler(struct ev *e);
int widget6_add_one(void *w);
void clear_palette(void);
void set_palette(unsigned char *pal);
void melee_play_menu_music(void);
void gui_shutdown(void);
void gui_init(void);
void queue_clear(void);
void clock_reset(void);
void galaxy_map_load_icons(void);
void system_view_load_sprites(void);
void planet_compute_bounds(void);
void colonies_init_scenario(void);
void fleets_init_scenario(void);
void dialog_palette_save(void);
void fleet_set_hook_a(void (*hook)());
void fleet_set_hook_b(void (*hook)());
void sub_01e660(void (*hook)());
void sub_01e670(void (*hook)());
void fleet_set_hook_c(void (*hook)());
void fleet_set_hook_d(void (*hook)());
void colony_set_hook(void (*hook)());
void sub_012850(), sub_011bc0(), sub_010bf0(), sub_010820(), sub_012520(), sub_010780();
void galaxy_map_free_icons(void);
void system_view_free_ship_sprites(void);
void colonies_free(void);
void fleets_shutdown(void);
void galaxy_map_load_toggles(void);
void gui_draw_deferred(void);
char sub_015d20(void);
int ui_get_event(int mask, struct ev *e);
char gui_dispatch_event(struct ev *e);
void clock_advance(void);
void queue_run_due_events(void);
void gui_draw_tooltip(struct point p);
char clock_is_paused(void);
void production_advance(void);
void digsite_advance(void);
void sub_01e680(void);
void fleet_update_all(void);
void sfx_stop(short n);
void galaxy_map_save_toggles(void);
void sub_016b10(void);
void ini_save(char *home);
void save_screenshot_pcx(void);
void show_help_screen(char mode);
void save_game_dialog(void);
char any_save_file_exists(void);
char load_game_dialog(void);
void ui_volume_control(void);
int slider_get_value_group(int a, int b);
void clock_set_speed(int speed);
int clock_get_speed(void);
void gui_group_push(void *g, struct point p);
void gui_group_pop(void);
void widget3_add_n(void *w, int n);
void gui_draw_all(void);
void race_dialog_start(int race, int node);

char interface_is_running(void);
void interface_redraw(struct ev *e);
char sub_014b00(struct ev *e);
void interface_set_mode(char m);
char interface_is_mode(char m);
void interface_push(void);
void interface_pop(void);

char sub_014b00(struct ev *e)
{
    struct point p;

    if (e->type == 1) {
        switch (e->key) {
        case 0x12E:
            save_screenshot_pcx();
            return 1;
        case 0x13B:
        case 0x186:
            show_help_screen(interface_mode);
            return 1;
        case 0x13C:
            interface_push();
            save_game_dialog();
            interface_pop();
            return 1;
        case 0x13D:
            if (!any_save_file_exists())
                break;
            interface_push();
            load_game_dialog();
            interface_pop();
            return 1;
        case 0x13E:
            interface_push();
            ui_volume_control();
            interface_pop();
            return 1;
        case 0x13F:
            race_dialog_start(0xB, 0xD2B);
            break;
        case 0x1B:
            if (interface_is_mode(6))
                break;
            interface_set_mode(6);
            return 0;
        }
    } else if (e->type == 0x2000 && e->key == 6) {
        dat_0aef14 = 1;
        dat_0aef18 = clock_get_speed();
        dat_0aef1c = 4000;
        p.x = 0;
        p.y = 0x1D5;
        gui_group_push(dat_0aeeb4, p);
        widget3_add_n(dat_0aef00, 1);
        gui_draw_all();
        dat_0aeeb2 = 1;
        return 1;
    }
    if (dat_0aeeb2) {
        switch (e->type) {
        case 0x2000:
            switch (e->key) {
            case 1:
                clock_set_speed(slider_get_value_group(0, 0));
                gui_group_pop();
                dat_0aeeb2 = 0;
            }
        }
        return 1;
    }
    return 0;
}
