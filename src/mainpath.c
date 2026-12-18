/* Game start-up, SC3.EXE 0x12EA0-0x1304F: the paths and options from the ini file, the random
   seed, audio, graphics, mouse, text; the autorun demo file. */

extern char dat_0a0060[], dat_0a0068[], dat_0a0070[], dat_0a0078[], dat_0a0080[], dat_0a008c[];
extern char dat_0a0094[];               /* the message when the pictures are missing */
extern char dat_0ae590[0x90], dat_0ae620[0x90], dat_0ae6b0[0x90], dat_0ae740[0x90];
extern char dat_0ae7d4[];               /* the demo file */
extern int dat_0ae7d0;
extern unsigned char palette_lut[768];

int ini_get_fallback(char *key, int index, char *out, int outmax);
void set_ini_base(char *base);
void set_game_path(int n, char *path);
long time(long *t);
void sub_061740(int seed);
void init_audio(void);
void load_audio_options(void);
void sub_09009a(short n);
void init_graphics(short mode);
int read_picture_header(int id);
void restore_text_mode(void);
int printf(char *fmt, ...);
void exit_game(int code);
void init_mouse(void);
void init_text_system(void);
unsigned char *q_movie_init(int x, int y, unsigned char *palette);
void q_movie_close(void);
void text_contexts_reset(void);
void load_text_db(void);
void text_db_close(void);
void enable_drawing(void);
int file_exists(char *path);
int sub_06a7d2(char *path, int flags, ...);
void dos_close(int h);
int atexit(void (*fn)(void));
void init_autorun_demo(void);

void init_game_paths(void)
{
    long t;

    init_autorun_demo();
    set_ini_base(dat_0a0060);
    ini_get_fallback(dat_0a0068, 1, dat_0ae590, 0x90);
    set_game_path(0, dat_0ae590);
    ini_get_fallback(dat_0a0070, 1, dat_0ae620, 0x90);
    set_game_path(4, dat_0ae620);
    ini_get_fallback(dat_0a0078, 1, dat_0ae6b0, 0x90);
    set_game_path(3, dat_0ae6b0);
    ini_get_fallback(dat_0a0080, 1, dat_0ae740, 0x90);
    set_game_path(5, dat_0ae740);
    time(&t);
    sub_061740(t);
    init_audio();
    load_audio_options();
    sub_09009a(0);
    init_graphics(ini_get_fallback(dat_0a008c, 1, 0, 0));
    if (!read_picture_header(1)) {
        restore_text_mode();
        printf(dat_0a0094);
        exit_game(1);
    }
    init_mouse();
    init_text_system();
    q_movie_init(0, 0, palette_lut);
    text_contexts_reset();
    load_text_db();
    enable_drawing();
}

void sub_012ff0(void)
{
    q_movie_close();
    text_db_close();
}

void sub_013000(void)
{
    dos_close(dat_0ae7d0);
}

void init_autorun_demo(void)
{
    if (!file_exists(dat_0ae7d4))
        dat_0ae7d0 = sub_06a7d2(dat_0ae7d4, 0x20, 0x10);
    else
        dat_0ae7d0 = sub_06a7d2(dat_0ae7d4, 0, 0x10);
    if (dat_0ae7d0 >= 0)
        atexit(sub_013000);
}
