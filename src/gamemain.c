/* The entry of the game, SC3.EXE 0x12D40-0x12E97: start, the logo and the credits screens (any
   key skips them), the opening movie, then the main menu. */

extern char dat_0b4858[];
extern unsigned char palette_lut[768];
extern char dat_0a0050[];               /* the ini key: skip the logo */
extern char dat_0a0054[];

void system_init(int argc, char **argv, char *env);
void init_game_paths(void);
void detect_performance_mode(void);
int poll_key(void);
int ini_get_fallback(char *key, int index, char *out, int outmax);
void reset_palette_lut(void);
int draw_picture_id(unsigned id);
void fade_in_palette(unsigned char *pal, int step);
void fade_out_palette(unsigned char *pal, short step);
void set_timer(int t);
int timer_expired(void);
int poll_event(void);
int poll_input_event(void);
void set_viewport(int x, int y);
void show_message_by_id(int id);
void music_play_with_trigger(short n, void *fn);
void init_game_subsystems(void);
void save_game(char *name);
void shutdown_game_subsystems(void);
void main_menu_loop(void);
void restore_text_mode(void);
void exit_game(int code);

void main(int argc, char **argv)
{
    system_init(argc, argv, dat_0b4858);
    init_game_paths();
    detect_performance_mode();
    if (!poll_key() && ini_get_fallback(dat_0a0050, 0, 0, 0) != -1) {
        reset_palette_lut();
        draw_picture_id(0x8B);
        fade_in_palette(palette_lut, 2);
        set_timer(0x9C4);
        while (!timer_expired() && !poll_event())
            ;
        fade_out_palette(palette_lut, 2);
        set_timer(1000);
        while (!timer_expired() && !poll_event())
            ;
    }
    if (!poll_key()) {
        set_viewport(0, 0x50);
        show_message_by_id(0x39B);
        set_timer(1000);
        while (!timer_expired() && !poll_event())
            ;
    }
    if (!poll_key()) {
        set_viewport(0, 0);
        show_message_by_id(0x39C);
    }
    if (!poll_key()) {
        show_message_by_id(0x39D);
        set_timer(1000);
        while (!timer_expired() && !poll_event())
            ;
    }
    poll_input_event();
    music_play_with_trigger(0x19, 0);
    init_game_subsystems();
    save_game(dat_0a0054);
    shutdown_game_subsystems();
    main_menu_loop();
    restore_text_mode();
    exit_game(0);
}
