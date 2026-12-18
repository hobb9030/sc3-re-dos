/* SC3.EXE 0x300C0-0x3020F: ui_widget_draw_label. */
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

void ui_widget_draw_label(short i, short color)
{
    short x, y, x2, y2;

    draw_begin();
    if (ui_button_bar[i].label && *ui_button_bar[i].label) {
        x = ui_button_bar[i].x + 2;
        y = ui_button_bar[i].y + 2;
        x2 = ui_button_bar[i].x + ui_button_bar[i].w - 3;
        y2 = ui_button_bar[i].y + ui_button_bar[i].h - 3;
        set_color(ui_button_bar[i].color);
        fill_rect(2, x, y, x2, y2);
        load_font(1);
        x = (ui_button_bar[i].w - text_width(ui_button_bar[i].label) + 1) / 2 + (ui_button_bar[i].x + 1);
        y = (ui_button_bar[i].h - cursor_h + 1) / 2 + (ui_button_bar[i].y + 1);
        set_text_pos(x + 1, y + 1);
        set_text_colors(0xD5, -1);
        draw_text(ui_button_bar[i].label);
        set_text_pos(x, y);
        set_text_colors(color, -1);
        draw_text(ui_button_bar[i].label);
    }
    draw_end();
}
