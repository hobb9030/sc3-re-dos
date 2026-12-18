/* Menu widgets, drafts (SC3.EXE 0x2FD80-0x303EF): ui_tooltip_draw, drawing a button of the
   button table (frame, centred label with a shadow), set label, highlight. In this module
   fill_rect is called with int parameters (no movsx of unsigned short arguments).
   ui_widget_draw_frame matches with the empty function sub_030350 after it (that ret is
   the aligned ret of ui_widget_draw_frame, as sub_043dd0 after ipx_get_interval_marker).
   ui_widget_draw: the original does mov eax,ebx twice and movsx edx,dx after the first
   call; int color with a (short) cast, unsigned short, int parameters do not change it.
   ui_widget_draw_label matches (rewrite round, 24.11): x and y are reused for the top left
   corner of the fill (x, y, x2, y2 - no x1/y1), statements in the order x, y, x2, y2, and the
   text position is (w - tw + 1) / 2 + (bar.x + 1) (parenthesised: the +1 goes to the field).
   Near round (24.11): ui_widget_draw - snippet tests: prototypes int/short/none for both callees,
   comma expressions, a label or block between the calls, a callee defined above in the same
   file, an int copy of i: wcc386 always hoists `movsx edx,dx` above the first call (the original
   does it after the call, between two `mov eax,ebx`). */
#include "../sprite.h"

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

void ui_widget_draw(short i, short color)
{
    ui_widget_draw_frame(i);
    ui_widget_draw_label(i, color);
}

int ui_widget_set_label(short i, char *s, short color)
{
    ui_button_bar[i].label = s;
    ui_widget_draw_label(i, color);
    if (color != 12)
        return i;
}
