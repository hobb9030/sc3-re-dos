/* The system view, SC3.EXE 0x22C40-0x22D9F: radar_draw_fleet. */
#include "sprite.h"

#pragma pack(1)
struct sv_planet {
    char pad0[0x1C];
    short x, y, r;                      /* +0x1C: on the screen */
    short rx, ry;                       /* +0x22: on the radar */
    short orbit;                        /* +0x26: the radius of the orbit on the radar */
};
struct sv_colony {
    char pad[8];
    signed char side;                   /* +0x08 */
};
struct sv_digsite {
    char pad[0xB];
    unsigned char b0 : 1, found : 1, b2 : 6; /* +0x0B */
    char padC[7];
    signed char race;                   /* +0x13 */
};
struct sv_event {
    int type;
    int key;
    int id;
};
#pragma pack()

extern short orbit_planet, dat_0e280e, dat_0e2812, dat_0e2814;
extern int sv_window_fleet, dat_0e2438, dat_0e23fc, dat_0e23d8[], dat_0e2408[];
extern unsigned char sv_window_mode;
extern char sv_marquee_active, dat_0e281d, dat_0e281c, dat_0e2818, dat_0e2819;
extern unsigned char dat_0b3304[], dat_0b3308[], dat_0b330c[];
extern int dat_0b3310[];
extern char dat_0a62fc[], dat_0a6300[], dat_0a6304[];

int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
int draw_line(short x1, short y1, short x2, short y2);
int line_to(short x, short y);
void draw_circle(int mode, int cx, int cy, int r, int color, int pixel);
int clear_screen(short color);
struct sprite *get_cached_picture(unsigned id, unsigned count);
char fleet_test_flag(int n, unsigned short flag);
void sub_015b10(int x, int y, int color, char *s);
void sub_015b40(int n);
struct sv_planet *planet_get(short n);
struct sv_colony *colony_find(short planet);
short digsite_find_by_planet(short planet);
struct sv_digsite *digsite_get(short n);
void widget1_set_flags(int w, int f, int on);
char colony_actions_available(void);
char colony_is_player_active(void);
void gui_draw_all(void);
void push_draw_origin(int x, int y);
void pop_draw_origin(void);
void interface_set_mode(int m);
void radar_draw_fleets(void);
void system_view_draw_background(void);
void system_view_draw_planets(void);
void system_view_draw_planet_labels(void);
void system_view_draw_hover(void);
void system_view_draw_fleet_window(void);
void system_view_clear_planet_area(void);
void planet_draw_orbit_anim(void);
void draw_window_separator(short x1, short x2, short x3, short y, short y2);
void system_view_open(void);
void system_view_close(void);
void system_view_click(void);
void system_view_redraw(void);
void system_view_refresh(void);

void radar_draw_fleet(int n, int x, int y, signed char side, int count)
{
    int color;

    if (n != sv_window_fleet)
        color = dat_0b3304[side];
    else if (side)
        color = dat_0b3308[side];
    else
        color = dat_0b330c[sv_window_mode];
    if (x < 0 || x > 0xEC || y < 0xEF || y > 0x1DF)
        return;
    set_color(color);
    draw_line(x - 2, y, x + 2, y);
    draw_line(x, y - 2, x, y + 2);
    draw_line(x + 2, y + 2, x + 4, y + 4);
    line_to(x + 7, y + 4);
    if (n == 0)
        sub_015b10(x + 4, y - 2, color, dat_0a62fc);
    else if (fleet_test_flag(n, 0x20))
        sub_015b10(x + 4, y - 2, color, dat_0a6300);
    sub_015b10(x + 5, y, color, dat_0a6304);
    sub_015b40(count);
}
