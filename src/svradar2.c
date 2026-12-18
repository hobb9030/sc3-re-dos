/* The system view, SC3.EXE 0x230B0-0x23387: system_view_redraw, system_view_refresh,
   system_view_handle_event. */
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
void system_view_draw_radar(void);

void system_view_redraw(void)
{
    clear_screen(0);
    draw_sprite(get_cached_picture(0x1900000, 1));
    widget1_set_flags(2, 2, !colony_actions_available());
    widget1_set_flags(3, 2, !colony_is_player_active());
    gui_draw_all();
    system_view_draw_background();
    system_view_draw_planets();
    system_view_draw_planet_labels();
    system_view_draw_hover();
    system_view_draw_radar();
    system_view_draw_fleet_window();
    draw_window_separator(0, 0x256, 0xED, 0xEC, 0x1DF);
    dat_0e2814 = orbit_planet;
    dat_0e281d = sv_marquee_active;
    dat_0e2812 = -1;
    dat_0e2438 = sv_window_fleet;
}

void system_view_refresh(void)
{
    struct sv_planet *pl;

    if (orbit_planet != dat_0e2814) {
        widget1_set_flags(2, 2, !colony_actions_available());
        widget1_set_flags(3, 2, !colony_is_player_active());
        gui_draw_all();
    }
    if (orbit_planet != dat_0e2814 || dat_0e280e != -1 || dat_0e280e != dat_0e2812) {
        system_view_clear_planet_area();
        system_view_draw_planet_labels();
        system_view_draw_planets();
    } else if (orbit_planet != -1) {
        pl = planet_get(orbit_planet);
        push_draw_origin(pl->x - pl->r, pl->y - pl->r);
        planet_draw_orbit_anim();
        pop_draw_origin();
    }
    system_view_draw_hover();
    system_view_draw_radar();
    if (sv_marquee_active || sv_marquee_active != dat_0e281d || dat_0e281c || dat_0e2818 || dat_0e2819 || dat_0e2438 != sv_window_fleet)
        system_view_draw_fleet_window();
    draw_window_separator(0, 0x256, 0xED, 0xEC, 0x1DF);
    dat_0e2814 = orbit_planet;
    dat_0e2812 = dat_0e280e;
    dat_0e281d = sv_marquee_active;
    dat_0e2438 = sv_window_fleet;
}

void system_view_handle_event(struct sv_event *ev)
{
    int m;

    switch (ev->type) {
    case 0x80:
        system_view_open();
        return;
    case 0x100:
        system_view_close();
        return;
    case 0x400:
        system_view_click();
        system_view_refresh();
        return;
    case 0x10:
        system_view_redraw();
        return;
    case 0x2000:
        if (ev->key == 3) {
            switch (ev->id) {
            case 0:
                interface_set_mode(1);
                return;
            case 2:
                m = ev->key;
                break;
            case 3:
                m = 4;
                break;
            case 4:
                m = 6;
                break;
            default:
                return;
            }
            interface_set_mode(m);
        }
        return;
    case 0x20:
        return;
    }
}
