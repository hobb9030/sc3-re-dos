/* Interface panels and audio options, drafts: ui_draw_slider (0x16330). It matches byte for byte,
   but the jump table of the next function, ui_volume_control (not written), lies right after it
   at 0x163F0, inside the range the module would replace: it joins upanel.c with
   ui_volume_control. */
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

void ui_draw_slider(x1, y1, x2, y2, active, value)
    int x1; int y1; int x2; int y2; char active; unsigned char value;
{
    set_color(0xF);
    draw_line(x1, y1, x1, y2);
    draw_line(x2, y1, x2, y2);
    set_color(0);
    fill_rect_engine(x1 + 1, y1, x2 - 1, y2, 2);
    set_color(active ? 4 : 0x12);
    fill_rect_engine(x1 + 1, y1, (x2 - x1 - 2) * value / 127 + (x1 + 1), y2, 2);
}
