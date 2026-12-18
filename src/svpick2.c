/* The system view, SC3.EXE 0x21E00-0x2244F: system_view_sfx_start, system_view_sfx_stop,
   system_view_sfx_update, system_view_click, system_view_draw_fleet_window. */
#include <stdlib.h>
#include "sprite.h"

#pragma pack(1)
struct sv_system {
    char pad[0x10];
    short count;                        /* +0x10: planets */
    short pad12;
    short first;                        /* +0x14 */
};
struct sv_planet {
    char pad[0x1C];
    short x, y, r;                      /* +0x1C: on the screen */
    short rx, ry;                       /* +0x22: on the radar */
};
struct sv_ship {
    signed char type;                   /* +0x00 */
    signed char crew;
    unsigned char b2;
    unsigned char kind;                 /* +0x03: 1 escort */
    struct sv_ship *next;               /* +0x04 */
};
struct sv_fleet {
    short system;                       /* +0x00 */
    short planet;                       /* +0x02 */
    unsigned char f0 : 7, at_planet : 1;    /* +0x04 */
    char pad5[5];
    int x, y;                           /* +0x0A: 16.16 */
    char pad12[0x10];
    signed char side;                   /* +0x22 */
};
struct sv_box {
    short x1, y1, x2, y2;
};
#pragma pack()

extern short current_system, dat_0e280a, dat_0e280c, dat_0e280e, dat_0b31ce;
extern char dat_0e2818, dat_0e2819, dat_0e281b, dat_0e281c, dat_0e281f;
extern int dat_0e23fc, dat_0e23d8[];
extern short orbit_planet;
extern char sv_drag_allowed, dat_0e281a, sv_marquee_active;
extern unsigned char sv_window_mode;
extern int sv_window_fleet, sv_radar_fleet, sv_radar_planet;
extern int sv_drag_x, sv_drag_y;      /* where the drag started */
extern int dat_0e23c0, dat_0e23c4, dat_0e23c8, dat_0e23cc, dat_0e23d0, dat_0e23d4;
extern int fleet_grid[6][5];            /* the fleet grid */
extern char fleet_grid_marked[6][5], fleet_grid_selected[6][5];
extern short dat_0b30be[6][5], dat_0b30fa[6][5];    /* the cells of the fleet window */
extern struct sprite dat_0e24a4[29];    /* the ship icons */
extern struct sv_box ship_icon_boxes[];      /* the box of each ship icon */
extern char dat_0a6224[], dat_0a6228[], dat_0a622c[];

int mouse_get_state(short *px, short *py);
struct sv_system *system_get(short n);
struct sv_planet *planet_get(short n);
int fleet_count(void);
struct sv_fleet *fleet_get(int n);
char fleet_test_flag(int n, unsigned short flag);
void play_sfx(short n, int loops, void *eos);
void sfx_stop(short n);
void system_view_mouse_state(void);
void system_view_pick_planet(void);
int system_view_pick_radar_fleet(void);
int system_view_pick_radar_planet(void);
void system_view_marquee(void);
void fleet_grid_clear(char all);
void fleet_grid_clear_selection(void);
char fleet_grid_partial_selection(void);
int fleet_split_by_selection(int n);
void system_view_refresh_fleet_window(int fleet);
void fleet_hold(int n, int target);
int fleet_get_side(int n);
char planet_test_flag(short n, unsigned short flag);
void fleet_set_planet(int n, short planet);
void interface_push(void);
void interface_pop(void);
void system_set_flag(short n, unsigned short flag, char on);
void fleet_set_destination(int n, short planet);
void draw_begin(void);
void draw_end(void);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
struct sprite *get_cached_picture(unsigned id, unsigned count);
void draw_sprite(struct sprite *s);
void draw_sprite_at(struct sprite *s, int x, int y);
void *load_font(int n);
int sprintf(char *buf, char *fmt, ...);
int text_width(char *s);
void sub_015b10(int x, int y, int color, char *s);
void gui_set_dash_origin(int x, int y);
void gui_draw_dash_h(int len);
void gui_draw_dash_v(int len);

void system_view_sfx_start(void)
{
    play_sfx(0xF13, 0, 0);
}

void system_view_sfx_stop(void)
{
    sfx_stop(0xF13);
}

void system_view_sfx_update(void)
{
    if (fleet_test_flag(0, 0x40))
        system_view_sfx_start();
    else
        system_view_sfx_stop();
}

/* a click in the system view: a planet of the view, a fleet or planet of the radar, the cells of
   the fleet window (a click toggles one, a drag selects a rectangle, the right button clears);
   a fleet picked on the radar becomes the fleet of the window, or the fleet of the window (or
   its selected part) follows it; a planet picked sends the fleet there or into its orbit */
void system_view_click(void)
{
    char radar;
    int r, j;
    int f;
    short p;
    struct sv_fleet *fl;

    system_view_mouse_state();
    radar = 0;
    dat_0e281a = 0;
    sv_radar_fleet = -1;
    sv_radar_planet = -1;
    sv_marquee_active = 0;
    dat_0e280e = -1;
    if (dat_0e280a < (short)0xEF)
        system_view_pick_planet();
    else if (dat_0e280c <= (short)0xEC) {
        sv_radar_fleet = system_view_pick_radar_fleet();
        radar = 1;
        if (sv_radar_fleet == -1)
            sv_radar_planet = system_view_pick_radar_planet();
    } else if (dat_0e280c >= (short)0xF0 && dat_0e280c < (short)0x255) {
        dat_0e281a = 1;
        system_view_marquee();
    }
    if (dat_0e2819) {
        if (dat_0e280a >= (short)0xEF && dat_0e280c >= (short)0xF0 && dat_0e280c <= (short)0x255) {
            if (sv_window_mode > (unsigned char)1)
                fleet_grid_clear_selection();
        } else
            fleet_grid_clear(1);
    }
    if (dat_0e2818 && sv_drag_allowed && dat_0e281a) {
        if (sv_marquee_active) {
            for (r = 0; r < 6; r++)
                for (j = 0; j < 5; j++)
                    if (fleet_grid_marked[r][j])
                        fleet_grid_selected[r][j] = 1;
        } else
            fleet_grid_selected[dat_0e23d4][dat_0e23d0] = !fleet_grid_selected[dat_0e23d4][dat_0e23d0];
        sv_drag_allowed = 0;
    }
    if (!dat_0e281c)
        return;
    if (dat_0e281a && sv_window_fleet != -1) {
        sv_drag_allowed = !fleet_get(sv_window_fleet)->side;
        sv_drag_x = dat_0e280c;
        sv_drag_y = dat_0e280a;
    }
    for (r = 0; r < 6; r++)
        for (j = 0; j < 5; j++)
            fleet_grid_marked[r][j] = 0;
    if (sv_radar_fleet == -1 && sv_radar_planet == -1 && radar) {
        fleet_grid_clear(1);
        return;
    }
    if (sv_radar_fleet != -1) {
        switch (sv_window_mode) {
        default:
            sv_window_fleet = sv_radar_fleet;
            if (!fleet_get(sv_window_fleet)->side)
                sv_window_mode = 2;
            else
                sv_window_mode = 4;
            system_view_refresh_fleet_window(sv_window_fleet);
            return;
        case 2:
        case 3:
            if (sv_radar_fleet == sv_window_fleet)
                return;
            if (fleet_grid_partial_selection())
                f = fleet_split_by_selection(sv_window_fleet);
            else
                f = sv_window_fleet;
            if (!f) {
                system_view_sfx_start();
                orbit_planet = -1;
            }
            fleet_hold(f, sv_radar_fleet);
            return;
        }
    }
    if (sv_radar_planet == -1 && dat_0e280e == -1)
        return;
    if (sv_radar_planet != -1) {
        p = dat_0e23d8[sv_radar_planet];
        f = sv_window_fleet > 0 ? sv_window_fleet : 0;
    } else {
        p = dat_0e280e;
        f = 0;
    }
    if ((char)fleet_get_side(f))
        return;
    if (fleet_grid_partial_selection())
        f = fleet_split_by_selection(f);
    fl = fleet_get(f);
    if (planet_test_flag(p, 0x100) && p == fl->planet && fl->at_planet) {
        fleet_set_planet(f, p);
        if (!f) {
            interface_push();
            current_system = fl->system;
            orbit_planet = fl->planet;
            system_set_flag(current_system, 2, 1);
            interface_pop();
        }
        return;
    }
    if (!f) {
        system_view_sfx_start();
        orbit_planet = -1;
    }
    fleet_set_destination(f, p);
}

/* the fleet window: the ships of fleet sv_window_fleet in their cells (with the crew of the player's
   ships), the selected ones framed, the rectangle being dragged */
void system_view_draw_fleet_window(void)
{
    struct sv_fleet *f;
    char buf[8];
    struct sv_ship *s;
    signed char t;
    int r;
    int x, y;
    int j;

    draw_begin();
    set_color(0x3F);
    fill_rect(2, 0xF0, 0xEF, 0x255, 0x1DF);
    draw_sprite(get_cached_picture(0x1900001, 1));
    f = fleet_get(sv_window_fleet);
    if (f) {
        load_font(2);
        set_color(0xE);
        for (r = 0; r < 6; r++) {
            for (j = 0; j < 5; j++) {
                s = (struct sv_ship *)fleet_grid[r][j];
                if (s) {
                    t = s->type;
                    x = dat_0b30be[r][j];
                    y = dat_0b30fa[r][j];
                    if (t == (signed char)0x15)
                        draw_sprite_at(&dat_0e24a4[t], x, y + 20);
                    else
                        draw_sprite_at(&dat_0e24a4[t], x, y);
                    if (!f->side) {
                        sprintf(buf, dat_0a622c, s->crew, s->kind ? dat_0a6224 : dat_0a6228);
                        sub_015b10(ship_icon_boxes[t].x2 + x - 2 - text_width(buf), ship_icon_boxes[t].y2 + y - 5, 0xE, buf);
                    }
                    if (fleet_grid_selected[r][j])
                        fill_rect(4, ship_icon_boxes[t].x1 + x - 1, ship_icon_boxes[t].y1 + y - 1, ship_icon_boxes[t].x2 + x + 1,
                                  ship_icon_boxes[t].y2 + y + 1);
                }
            }
        }
    }
    if (sv_marquee_active) {
        gui_set_dash_origin(dat_0e23c8, dat_0e23cc);
        gui_draw_dash_h(dat_0e23c0 - dat_0e23c8);
        gui_draw_dash_v(dat_0e23c4 - dat_0e23cc);
        gui_draw_dash_h(dat_0e23c8 - dat_0e23c0);
        gui_draw_dash_v(dat_0e23cc - dat_0e23c4);
    }
    draw_end();
}
