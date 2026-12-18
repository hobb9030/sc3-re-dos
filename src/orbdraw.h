/* The orbit view, SC3.EXE 0x1DD20-0x1E68F: declarations shared by orbdraw.c, orbdraw2.c,
   orbicon.c and wip/orbdrwip.c. */
#ifndef ORBDRAW_H
#define ORBDRAW_H

#include <string.h>
#include "orbitdlg.h"

#pragma pack(1)
struct widget2 {
    int x1, y1, x2, y2;
};
struct dig {
    short planet;
    short x, y;                     /* +0x02 */
    char pad6;
    int total;                      /* +0x07 */
    unsigned short flags;           /* +0x0B */
    int done;                       /* +0x0D */
};
struct ship {
    unsigned char type;
    signed char crew;               /* +0x01 */
    char pad2;
    unsigned char level;            /* +0x03 */
};
#pragma pack()

extern struct point orbit_code_static;
extern struct point orbit_suit_point;
extern short orbit_marker_x, orbit_marker_y;
extern short orbit_crew_items[17];
extern short orbit_top_items[3];
extern short orbit_slot_object[2][17];
extern struct ship *orbit_slot_ship[2][17];
extern int orbit_text_ctx;
extern int orbit_hook_a, orbit_hook_b;
extern short current_system;
extern int cursor_h;
extern char dat_0a613c[];           /* "%d%%" */
extern char dat_0a6144[];           /* "/" */
extern char orbit_panel_save[];

void draw_begin(void);
void draw_end(void);
void gui_set_draw_enabled(char on);
void bar_set_value(int n, int v);
void bar_set_color_full(int n, int c);
void bar_set_color_empty(int n, int c);
void widget4_draw_all(void);
int plasma_map_sample(struct point p);
void plasma_map_init(void);
int race_planet_suitability(signed char r, short planet, int temp);
signed char res_of_object(signed char k);
char planet_is_visited(short n);
void set_clip_rect_wh(short x, short y, short w, short h);
void reset_clip_rect(void);
void sub_061740(int seed);
int set_color(short c);
int draw_line(short x1, short y1, short x2, short y2);
void *get_cached_picture(unsigned id, unsigned count);
void draw_sprite(void *s);
void draw_sprite_at(void *s, int x, int y);
void widget2_draw_one(int n);
struct widget2 *widget2_ptr_checked(int n);
void *load_font(int n);
void set_text_colors(int fg, int bg);
void set_text_pos(int x, int y);
int text_width(char *s);
void draw_text(char *s);
int sprintf(char *buf, char *fmt, ...);
char *itoa(int value, char *buf, int radix);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
void text_context_activate(int n);
void system_view_draw_planet_tooltip(int a, int b, short planet);
signed char res_dispatch(signed char k, int arg);
unsigned char race_get_kind(signed char race);
int fleet_find_orbiting(short planet);

void orbit_update_suitability(struct point p);
void orbit_draw_planet_surface(void);
void orbit_draw_panel_bg(void);
void orbit_draw_colony_dig(void);
void orbit_draw_planet_tooltip(void);
void orbit_redraw_overlay(void);
void orbit_draw_resource_counters(void);
void orbit_draw_crew_counters(void);
void orbit_draw_ship_counters(void);
unsigned orbit_object_count(int fleet, int o);

#endif
