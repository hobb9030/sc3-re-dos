/* Interface panels and audio options, SC3.EXE 0x16280-0x1632F: ui_draw_panel_title,
   ui_erase_panel_title. */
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

void ui_draw_panel_title(char *s)
{
    int w, x;

    load_font(1);
    w = text_width(s) + 1;
    x = (0x27F - w) / 2;
    w += x;
    dat_0af020 = sprite_init();
    capture_rect(&dat_0af020, x, 0x1E, w, cursor_h + 0x1E);
    draw_text_shadowed(0xF, x, 0x1E, s);
}

void ui_erase_panel_title(void)
{
    draw_sprite(&dat_0af020);
    sprite_free(&dat_0af020);
}
