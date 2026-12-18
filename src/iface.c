/* The game's interface, SC3.EXE 0x14530-0x14AFF: interface_reset, interface_set_mode,
   interface_is_mode, interface_set_pending_mode, interface_get_pending_mode, restore_loaded_view,
   interface_push, interface_pop, interface_enter_fullscreen, interface_leave_fullscreen,
   interface_redraw, init_game_subsystems, shutdown_game_subsystems, interface_is_running,
   interface_stop, game_interface_loop. */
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

void interface_reset(void)
{
    interface_depth = 0;
    interface_mode = 0;
    interface_pending_mode = 0;
    dat_0aee9a = 0;
    draw_begin();
    reset_palette_lut();
    clear_screen(0);
    draw_end();
    poll_input_event();
}

void interface_set_mode(char m)
{
    if (m != interface_mode) {
        interface_pending_mode = interface_mode;
        ui_post_event(0x100, (unsigned char)interface_mode);
        dat_0aee9a = m;
    }
}

char interface_is_mode(char m)
{
    return m == interface_mode;
}

void interface_set_pending_mode(char m)
{
    interface_pending_mode = m;
}

char interface_get_pending_mode(void)
{
    return interface_pending_mode;
}

void restore_loaded_view(void)
{
    if (interface_pending_mode == (char)0 || interface_pending_mode == (char)6
            || interface_pending_mode == (char)1 && !system_is_navigable()
            || interface_pending_mode == (char)3 && !colony_actions_available()
            || interface_pending_mode == (char)4 && !colony_is_player_active())
        interface_pending_mode = 2;
    system_view_sfx_update();
}

void interface_push(void)
{
    struct ev e;
    int x, y;

    if (++interface_depth == 1) {
        interface_pending_mode = interface_mode;
        draw_end();
        if (interface_mode != (char)6) {
            mouse_get_state(&x, &y);
            e.type = 0x100;
            e.key = 0;
            e.x = x;
            e.y = y;
            e.time = get_ticks();
            interface_redraw(&e);
            interface_mode = 0;
            clock_pause();
        }
    }
}

void interface_pop(void)
{
    struct ev e;
    int y, x;

    if (--interface_depth == 0 && interface_is_running()) {
        draw_begin();
        if (interface_pending_mode != (char)6) {
            interface_mode = interface_pending_mode;
            mouse_get_state(&x, &y);
            e.type = 0x80;
            e.key = 0;
            e.x = x;
            e.y = y;
            e.time = get_ticks();
            interface_redraw(&e);
            clock_resume();
        }
    }
}

void interface_enter_fullscreen(char full)
{
    if (++dat_0aee90 == 1)
        sub_015a50(0, 0, full ? 0x280 : 0x256, 0x1E0);
}

void interface_leave_fullscreen(void)
{
    dat_0aee90--;
}

void interface_redraw(struct ev *e)
{
    struct ev copy;

    if (sub_014b00(e))
        return;
    switch (interface_mode) {
    case 1:
        galaxy_map_handle_event(e);
        break;
    case 2:
        system_view_handle_event(e);
        break;
    case 3:
        orbit_view_handle_event(e);
        break;
    case 4:
        colony_view_handle_event(e);
        break;
    case 5:
        break;
    case 6:
        interface_menu_handler(e);
        break;
    }
    if (e->type == 0x80) {
        if (interface_mode != (char)6) {
            widget6_add_one(dat_0aee9c);
            clock_resume();
        }
        clear_palette();
        draw_end();
        set_palette(palette_lut);
        draw_begin();
        melee_play_menu_music();
    }
    if (e->type == 0x100) {
        clock_pause();
        gui_shutdown();
        if (interface_depth == 0) {
            interface_mode = dat_0aee9a;
            dat_0aee9a = 0;
            if (interface_mode) {
                copy = *e;
                copy.type = 0x80;
                interface_redraw(&copy);
            }
        }
    }
}

void init_game_subsystems(void)
{
    gui_init();
    queue_clear();
    clock_reset();
    galaxy_map_load_icons();
    system_view_load_sprites();
    planet_compute_bounds();
    colonies_init_scenario();
    fleets_init_scenario();
    dialog_palette_save();
    fleet_set_hook_a(sub_012850);
    fleet_set_hook_b(sub_011bc0);
    sub_01e660(sub_010bf0);
    sub_01e670(sub_010820);
    fleet_set_hook_c(sub_012520);
    fleet_set_hook_d(sub_010780);
    colony_set_hook(0);
}

void shutdown_game_subsystems(void)
{
    gui_shutdown();
    galaxy_map_free_icons();
    system_view_free_ship_sprites();
    colonies_free();
    fleets_shutdown();
}

char interface_is_running(void)
{
    return interface_running;
}

void interface_stop(void)
{
    interface_running = 0;
}

void game_interface_loop(void)
{
    struct ev e;
    int t1, t2, t3, lim;

    t1 = 0;
    interface_running = 1;
    galaxy_map_load_toggles();
    interface_reset();
    interface_pending_mode = 1;
    restore_loaded_view();
    t2 = 0;
    t3 = 0;
    interface_set_mode(interface_pending_mode);
    while (interface_is_running()) {
        draw_begin();
        gui_draw_deferred();
        if (sub_015d20()) {
            ui_get_event(0xF, &e);
            if (!gui_dispatch_event(&e))
                interface_redraw(&e);
        }
        while (ui_get_event(0x7FF0, &e))
            interface_redraw(&e);
        e.type = 0x400;
        e.key = 1;
        interface_redraw(&e);
        clock_advance();
        queue_run_due_events();
        gui_draw_tooltip(*(struct point *)&e.x);
        draw_end();
        if (!interface_is_running())
            break;
        if (!clock_is_paused() && get_ticks() - t1 > 1000) {
            draw_begin();
            production_advance();
            digsite_advance();
            sub_01e680();
            draw_end();
            t1 = get_ticks();
        }
        if (get_ticks() - t2 > 2000) {
            if (interface_is_mode(1))
                ui_post_event(0x4000, 0x20);
            t2 = get_ticks();
        }
        lim = interface_is_mode(2) ? 50 : 500;
        if (get_ticks() - t3 > lim) {
            draw_begin();
            fleet_update_all();
            draw_end();
            t3 = get_ticks();
        }
    }
    sfx_stop(-2);
    e.type = 0x100;
    dat_0aee9a = 0;
    interface_redraw(&e);
    galaxy_map_save_toggles();
    sub_016b10();
    ini_save(dat_0b4858);
}
