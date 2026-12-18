/* Movies with a message and its voice, SC3.EXE 0x13A90-0x13DE2: the speed of the machine, a movie
   played up to a frame with a sound, fading the music in and out around it. The module starts
   with the initial value of the table of show_message_by_id. */

extern char dat_0ae808;                 /* a slow machine: no voice with the messages */
extern unsigned char q_header[];
extern int q_frame_no;
extern unsigned char palette_lut[768];
extern char dat_0a01c4[];

int ini_get_fallback(char *key, int index, char *out, int outmax);
char voice_enabled(void);
char voice_enable(char on);
char *build_asset_path(int kind, int n);
int q_movie_open(char *name, unsigned bufsize);
void q_movie_close(void);
int get_ticks(void);
void q_movie_render_frame(void);
void q_frame_commit(void);
int q_movie_sync_frame(int fps, int fade);
int clear_screen(short color);
void play_sfx(short n, int loops, void *eos);
void sfx_prepare(short n);
void sfx_stop(short n);
void hide_mouse_cursor(void);
void present_screen_cursor(void);
void reset_palette_lut(void);
void fade_out_palette(unsigned char *pal, short step);
void delay_ticks(int n);
int poll_event(void);
int poll_key(void);
int poll_input_event(void);
void music_set_sequence_volume(short n, unsigned char v, int ms);
void set_cursor_arrow(void);
short get_draw_depth(void);
void draw_begin(void);
void draw_end(void);

/* the speed of the machine: from the ini file, else the time of 10 frames of a movie */
void detect_performance_mode(void)
{
    int r;
    int t0;
    int i;
    char voice;
    int dt;

    r = ini_get_fallback(dat_0a01c4, 1, 0, 0);
    if (r >= 0) {
        dat_0ae808 = r > 0;
        return;
    }
    voice = voice_enabled();
    voice_enable(0);
    if (q_movie_open(build_asset_path(4, 0x38D), 0)) {
        t0 = get_ticks();
        for (i = 0; i < 10; i++) {
            q_movie_render_frame();
            q_frame_commit();
        }
        dt = get_ticks() - t0;
        q_movie_close();
        clear_screen(0);
        if (dt > 0x3B6)
            dat_0ae808 = 1;
    }
    voice_enable(voice);
}

/* play movie ID (asset kind 4) up to frame FRAMES (0 = all) with sound SFX; a click stops it */
void sub_013ba0(int id, int frames, short sfx, unsigned char fade)
{
    char played;

    if (id == 0) {
        if (sfx)
            play_sfx(sfx, 1, 0);
        return;
    }
    if (!q_movie_open(build_asset_path(4, id), 0))
        return;
    hide_mouse_cursor();
    reset_palette_lut();
    clear_screen(0);
    present_screen_cursor();
    played = 0;
    if (sfx)
        sfx_prepare(sfx);
    do {
        q_movie_render_frame();
        q_frame_commit();
        q_movie_sync_frame(q_header[0x10], fade);
        if (sfx && !played) {
            played = 1;
            play_sfx(sfx, 1, 0);
        }
    } while ((frames == 0 || frames >= q_frame_no) && q_frame_no > 0 && !poll_event());
    if (sfx)
        sfx_stop(sfx);
    q_movie_close();
    if (id == 0x39B) {
        fade_out_palette(palette_lut, 1);
        delay_ticks(1000);
    }
    if (id != 0x39D) {
        reset_palette_lut();
        clear_screen(0);
        present_screen_cursor();
    }
}

void sub_013cb0(void)
{
    music_set_sequence_volume(-2, 0, 2000);
    delay_ticks(1000);
    fade_out_palette(palette_lut, 1);
    poll_input_event();
}

void sub_013cf0(void)
{
    music_set_sequence_volume(-2, 0x7F, 1000);
    delay_ticks(1000);
    set_cursor_arrow();
    poll_input_event();
}

/* a message movie with its voice; on a slow machine the voice is a sound effect instead */
void show_message_by_id(int id)
{
    struct {
        short id, sfx;
    } tab[24] = {
        { 0x385, 0xEF3 }, { 0x386, 0xEF4 }, { 0x387, 0xEF5 }, { 0x388, 0xEF6 }, { 0x389, 0xEF7 },
        { 0x38A, 0xEF8 }, { 0x38B, 0xEF9 }, { 0x38D, 0xEFB }, { 0x38E, 0xEFC }, { 0x38F, 0xEFD },
        { 0x390, 0xEFE }, { 0x391, 0xEFF }, { 0x392, 0xF00 }, { 0x393, 0xF01 }, { 0x394, 0xF02 },
        { 0x395, 0xF03 }, { 0x396, 0xF04 }, { 0x397, 0xF05 }, { 0x398, 0xF06 }, { 0x399, 0xF07 },
        { 0x39A, 0xF08 }, { 0x39B, 0xF09 }, { 0x39C, 0xF0A }, { 0x39D, 0xF0B }
    };
    char voice;
    short sfx;
    int i;

    if (poll_event())
        return;
    voice = voice_enabled();
    sfx = 0;
    if (dat_0ae808) {
        voice_enable(0);
        for (i = 0; i < 24; i++) {
            if (id == tab[i].id) {
                sfx = tab[i].sfx;
                break;
            }
        }
    } else {
        voice_enable(1);
    }
    if (get_draw_depth()) {
        draw_end();
        sub_013ba0(id, 0, sfx, 1);
        draw_begin();
    } else {
        sub_013ba0(id, 0, sfx, 1);
    }
    voice_enable(voice);
    poll_key();
    delay_ticks(100);
}
