/* Interface panels and audio options, SC3.EXE 0x16A20-0x16B8F: load_audio_options, sub_016b10.
   */
#include "sprite.h"

extern struct sprite dat_0af020;        /* the screen under the panel title */
extern int cursor_h;
extern char dat_0a1134[];               /* the ini key of the audio options */
extern char dat_0a113c[];               /* its format */

void *load_font(int n);
int text_width(char *s);
void draw_text_shadowed(int color, int x, int y, char *s);
int draw_line(short x1, short y1, short x2, short y2);
int set_color(short c);
void fill_rect_engine(short x0, short y0, short x1, short y1, unsigned mode);
int ini_get_fallback(char *key, int index, char *out, int outmax);
void ini_delete(char *key);
void ini_set(short at_end, char *line);
int sprintf(char *buf, char *fmt, ...);
char music_enable(char on);
char sound_enable(char on);
char voice_enable(char on);
char music_enabled(void);
char sound_enabled(void);
char voice_enabled(void);
void dialog_text_mode_set(char m);
char dialog_text_mode_get(void);
unsigned char music_volume(void);
unsigned char sound_volume(void);
unsigned char voice_volume(void);
unsigned char set_music_volume(unsigned char v);
unsigned char set_sound_volume(unsigned char v);
unsigned char set_voice_volume(unsigned char v);

void load_audio_options(void)
{
    if (ini_get_fallback(dat_0a1134, 0, 0, 0) == -1)
        return;
    music_enable(ini_get_fallback(dat_0a1134, 1, 0, 0));
    sound_enable(ini_get_fallback(dat_0a1134, 2, 0, 0));
    voice_enable(ini_get_fallback(dat_0a1134, 3, 0, 0));
    dialog_text_mode_set(ini_get_fallback(dat_0a1134, 4, 0, 0));
    set_music_volume(ini_get_fallback(dat_0a1134, 5, 0, 0));
    set_sound_volume(ini_get_fallback(dat_0a1134, 6, 0, 0));
    set_voice_volume(ini_get_fallback(dat_0a1134, 7, 0, 0));
}

void sub_016b10(void)
{
    char buf[0x50];

    sprintf(buf, dat_0a113c, (unsigned char)music_enabled(), (unsigned char)sound_enabled(),
            (unsigned char)voice_enabled(), (unsigned char)dialog_text_mode_get(), music_volume(),
            sound_volume(), voice_volume());
    ini_delete(dat_0a1134);
    ini_set(1, buf);
}
