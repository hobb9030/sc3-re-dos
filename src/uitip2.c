/* Interface tooltips, SC3.EXE 0x2FD80-0x2FF7F: drawing the tooltip of the widget under the mouse after its delay (found by permute.py). */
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

void ui_tooltip_draw(void)
{
    unsigned short x1, y1, x2, y2;
    short mx, my;

    if (tooltip_hover < (char)0 || get_ticks() <= tooltip_time)
        return;
    mouse_get_state(&mx, &my);
    if (tooltip_sprite.used && tooltip_sprite.surf.x == mx && tooltip_sprite.surf.y == my)
        return;
    draw_begin();
    push_draw_origin(0, 0);
    if (tooltip_sprite.used) {
        draw_sprite(&tooltip_sprite);
        sprite_free(&tooltip_sprite);
    }
    if (*ui_button_bar[tooltip_hover].tooltip) {
        load_font(1);
        x1 = mx - text_width(ui_button_bar[tooltip_hover].tooltip) / 2;
        y1 = my + 20;
        x2 = text_width(ui_button_bar[tooltip_hover].tooltip) + x1 + 4;
        y2 = (short)cursor_h + y1 + 2;
        if (y2 > 479) {
            y1 = 479 - (y2 - y1);
            y2 = 479;
        }
        if (x2 > 639) {
            x1 = 639 - (x2 - x1);
            x2 = 639;
        }
        capture_rect(&tooltip_sprite, x1, y1, x2, y2);
        set_color(0);
        fill_rect(1, x1, y1, x2, y2);
        set_color(14);
        fill_rect(2, x1 + 1, y1 + 1, x2 - 1, y2 - 1);
        set_text_pos(x1 + 2, y1 + 2);
        set_text_colors(0, 14);
        draw_text(ui_button_bar[tooltip_hover].tooltip);
    }
    pop_draw_origin();
    draw_end();
}
