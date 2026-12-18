/* Menu widgets, SC3.EXE 0x2FF80-0x300BF: erase the tooltip, start its one-second timer when
   the mouse moves to another item, free it; the menu and battle music (a random track unless
   one already plays; over a network link the network track). */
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

void ui_tooltip_erase(void)
{
    if (tooltip_sprite.used) {
        draw_begin();
        push_draw_origin(0, 0);
        draw_sprite(&tooltip_sprite);
        pop_draw_origin();
        sprite_free(&tooltip_sprite);
        draw_end();
    }
}

void ui_tooltip_set_hover(void)
{
    if (tooltip_shown != tooltip_hover) {
        if (tooltip_hover >= 0)
            tooltip_time = get_ticks() + 1000;
        else
            tooltip_time = -1;
        tooltip_shown = tooltip_hover;
        ui_tooltip_erase();
    }
}

void ui_tooltip_free(void)
{
    sprite_free(&tooltip_sprite);
}

void melee_play_menu_music(void)
{
    int i;

    for (i = 0; i < 4; i++)
        if (music_is_playing(menu_music_tracks[i]))
            return;
    music_play_with_trigger(menu_music_tracks[sub_06171c() & 3], 0);
}

void melee_play_battle_music(void)
{
    int i;

    if (link_active) {
        if (link_kind == (char)3)
            music_play_with_trigger(0x1D, 0);
        else
            music_stop(-2);
    } else {
        for (i = 0; i < 2; i++)
            if (music_is_playing(battle_music_tracks[i]))
                return;
        music_play_with_trigger(battle_music_tracks[sub_06171c() & 1], 0);
    }
}
