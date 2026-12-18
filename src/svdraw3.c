/* The system view, SC3.EXE 0x22A30-0x22C3F: system_view_clear_planet_area,
   planet_draw_orbit_anim, system_view_draw_planets, system_view_layout_fleets. */
#include "sprite.h"

#pragma pack(1)
struct sv_planet {
    char pad0[4];
    unsigned pic;                       /* +0x04 */
    char pad8[0x14];
    short x, y, r;                      /* +0x1C: on the screen */
    short rx, ry;                       /* +0x22: on the radar */
};
struct sv_box {
    short x1, y1, x2, y2;
};
struct sv_fleet {
    short system;                       /* +0x00 */
    char pad2[8];
    int x, y;                           /* +0x0A: 16.16 */
    char pad12[0x10];
    signed char side;                   /* +0x22 */
    char pad23[8];
    unsigned char count;                /* +0x2B */
};
#pragma pack()

extern short current_system, orbit_planet, dat_0e2816, dat_0e2810, dat_0e280e;
extern unsigned dat_0b32b8[16];         /* the backgrounds */
extern struct sprite dat_0e2000[32];
extern int dat_0e2444, dat_0b30b8, dat_0b32f8;
extern short dat_0b32fc[4];
extern int dat_0b3320, dat_0b3324;
extern char dat_0b3328;

char system_test_flag(short n, unsigned short flag);
char planet_test_flag(short n, unsigned short flag);
struct sprite *get_cached_picture(unsigned id, unsigned count);
struct sv_planet *planet_get(short n);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
int draw_line(short x1, short y1, short x2, short y2);
int move_to(short x, short y);
int line_to(short x, short y);
int put_pixel(short x, short y, short c);
int get_ticks(void);
void push_draw_origin(int x, int y);
void pop_draw_origin(void);
void system_view_load_planet_frames(short p);
int fleet_count(void);
struct sv_fleet *fleet_get(int n);
signed char fleet_get_ship_race(int n);
int fleet_find_next_by_planet(short planet, int i);
void radar_draw_fleet(int n, short x, short y, int side, int count);
void race_set_flag(signed char r, unsigned short flag, char on);
void *load_font(int n);
void system_view_draw_planet_tooltip(int a, int b, short planet);
void planet_draw_orbit_marker(short n, short color);

void system_view_clear_planet_area(void)
{
    set_color(0);
    fill_rect(2, dat_0e2444, 0, 0x255, 0xEF);
}

void planet_draw_orbit_anim(void)
{
    draw_sprite(&dat_0e2000[dat_0b30b8]);
    if (get_ticks() - dat_0b32f8 > 60) {
        dat_0b32f8 = get_ticks();
        dat_0b30b8 = (dat_0b30b8 + 1) % 32;
    }
    planet_draw_orbit_marker(orbit_planet, 2);
}

void system_view_draw_planets(void)
{
    short p;
    int x, y, r;
    struct sv_planet *pl;

    system_view_load_planet_frames(orbit_planet);
    for (p = dat_0e2816; p <= dat_0e2810; p++) {
        pl = planet_get(p);
        y = pl->y;
        r = pl->r;
        x = pl->x;
        push_draw_origin(x - r, y - r);
        if (p == orbit_planet)
            planet_draw_orbit_anim();
        else
            draw_sprite(get_cached_picture(pl->pic, 1));
        pop_draw_origin();
    }
}

/* the fleets at each planet on the radar: a column per side, 8 pixels apart */
void system_view_layout_fleets(void)
{
    short xs[4], idx[4], ys[4];
    short p;
    int k, f, n, side;
    struct sv_planet *pl;
    struct sv_fleet *fl;

    for (p = dat_0e2816; p <= dat_0e2810; p++) {
        pl = planet_get(p);
        for (k = 0; k < 4; k++) {
            idx[k] = -1;
            xs[k] = pl->rx + dat_0b32fc[k];
            ys[k] = pl->ry + 4;
        }
        f = -1;
        n = 0;
        while ((f = fleet_find_next_by_planet(p, f)) > -1) {
            fl = fleet_get(f);
            side = fl->side;
            if (side < 0)
                continue;
            if (idx[side] == -1)
                idx[side] = n++;
            k = idx[side];
            fl->x = xs[k] << 16;
            fl->y = ys[k] << 16;
            ys[k] += 8;
        }
    }
}
