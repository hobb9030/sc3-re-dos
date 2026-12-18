/* Menu widgets, SC3.EXE 0x303C0-0x303EF: ui_widget_highlight - redraws the label of the
   previous button in the normal colour (0x1E) and of the current one highlighted (0xC). */
#include "sprite.h"

#pragma pack(1)
struct ui_widget {                  /* 0x1D bytes */
    int x, y, h, w;                 /* +0x00 */
    char f10;
    signed char color;              /* +0x11: fill */
    signed char hi, lo;             /* +0x12: frame colours */
    char f14;
    char *label;                    /* +0x15 */
    char *tooltip;                  /* +0x19 */
};
#pragma pack()

extern struct ui_widget ui_button_bar[];
extern struct sprite tooltip_sprite;
extern int tooltip_time;
extern short tooltip_hover, tooltip_shown;
extern short menu_music_tracks[4], battle_music_tracks[2];
extern char link_kind;
extern short link_active;
extern int cursor_h;

int get_ticks(void);
int mouse_get_state(short *px, short *py);
void draw_begin(void);
void push_draw_origin(short x, short y);
void pop_draw_origin(void);
struct font *load_font(int n);
int text_width(char *s);
void set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
void set_text_pos(int x, int y);
void set_text_colors(int fg, int bg);
void draw_text(char *s);
int move_to(short x, short y);
int line_to(short x, short y);
int put_pixel(short x, short y, short c);
int music_is_playing(short n);
void music_play_with_trigger(short n, void *fn);
void music_stop(short n);
int sub_06171c(void);

void ui_tooltip_erase(void);
void ui_widget_draw_label(short i, short color);

void ui_widget_highlight(short cur, short prev)
{
    draw_begin();
    if (prev >= 0)
        ui_widget_draw_label(prev, 0x1E);
    ui_widget_draw_label(cur, 0xC);
    draw_end();
}
