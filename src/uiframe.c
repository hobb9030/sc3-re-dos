/* Menu widgets, SC3.EXE 0x30210-0x3035F: ui_widget_draw_frame - the bevelled frame of a button
   of the button table - and the empty sub_030350 after it: its ret is the shared aligned ret
   of ui_widget_draw_frame (as sub_043dd0 after ipx_get_interval_marker). */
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

void ui_widget_draw_frame(short i)
{
    short x1, y1, x2, y2;

    if (!ui_button_bar[i].label || !*ui_button_bar[i].label)
        return;
    {
        x1 = ui_button_bar[i].x + 2;
        y1 = ui_button_bar[i].y + 2;
        x2 = ui_button_bar[i].x + ui_button_bar[i].w - 4;
        y2 = ui_button_bar[i].y + ui_button_bar[i].h - 4;
        set_color(ui_button_bar[i].color);
        fill_rect(1, x1, y1, x2 + 1, y2 + 1);
        set_color(ui_button_bar[i].hi);
        move_to(x2 + 2, y1 - 1);
        line_to(x1 - 1, y1 - 1);
        line_to(x1 - 1, y2 + 2);
        set_color(ui_button_bar[i].lo);
        line_to(x2 + 2, y2 + 2);
        line_to(x2 + 2, y1 - 1);
        put_pixel(x1 - 1, y2 + 2, 7);
        put_pixel(x2 + 2, y1 - 1, 7);
    }
}

/* empty: its ret is the shared (aligned) ret of ui_widget_draw_frame */
void sub_030350(void)
{
}
