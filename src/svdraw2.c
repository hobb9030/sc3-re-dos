/* The system view, SC3.EXE 0x226D0-0x22A2F: planet_draw_orbit_marker,
   system_view_draw_planet_tooltip. */
#include "sprite.h"

#pragma pack(1)
struct sv_planet {
    char pad0[2];
    unsigned char f0 : 4, colony : 1, dig : 1, f6 : 1, moon : 1;   /* +0x02 */
    char pad3;
    unsigned pic;                       /* +0x04 */
    char pad8[4];
    int resources;                      /* +0x0C */
    int temp_lo, temp_hi;               /* +0x10 */
    unsigned char oxygen, nitrogen, ammonia, methane;   /* +0x18 */
    short x, y, r;                      /* +0x1C: on the screen */
    short rx, ry;                       /* +0x22: on the radar */
};
struct sv_colony {
    char pad[0x38];
    unsigned char percent;              /* +0x38 */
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
extern int cursor_h;
extern char dat_0a6240[], dat_0a6248[], dat_0a6250[], dat_0a6258[], dat_0a6264[], dat_0a6268[];
extern char dat_0a6270[], dat_0a6284[], dat_0a629c[], dat_0a62b4[], dat_0a62cc[], dat_0a62e4[];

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
void planet_screen_box(struct sv_planet *p, struct sv_box *b);
char *planet_format_name(short n);
struct sv_colony *colony_find(short planet);
short digsite_find_by_planet(short planet);
char digsite_test_flag(short n, unsigned short flag);
int sprintf(char *buf, char *fmt, ...);
void sub_015b10(int x, int y, int color, char *s);

/* corner marks around planet N */
void planet_draw_orbit_marker(short n, short color)
{
    struct sv_planet *p;
    struct sv_box b;
    int q;

    p = planet_get(n);
    if (!p)
        return;
    planet_screen_box(p, &b);
    q = (b.y2 - b.y1 + 1) / 4;
    set_color(color);
    draw_line(b.x1, b.y1 + q, b.x1, b.y1);
    line_to(b.x1 + q, b.y1);
    draw_line(b.x2, b.y1 + q, b.x2, b.y1);
    line_to(b.x2 - q, b.y1);
    draw_line(b.x2, b.y2 - q, b.x2, b.y2);
    line_to(b.x2 - q, b.y2);
    draw_line(b.x1, b.y2 - q, b.x1, b.y2);
    line_to(q + b.x1, b.y2);
}

/* the description of planet PLANET at (X, Y) (X < 0: at the left of the planet, moved left to fit
   the screen): "MOON"/"PLANET" and the name, the colony share, "DIG" (a dig site) or "ANOMALY"
   (one not found yet) - beside the colony or under the name -, resources, temperature and the
   four gases in two columns */
void system_view_draw_planet_tooltip(int x, int y, short planet)
{
    char buf[0x50];
    int lh;
    int x2, y2, y3;
    struct sv_planet *pl;
    int tx;
    int yy;
    short d;
    char *s;
    int x3;

    if (planet < 0)
        return;
    pl = planet_get(planet);
    if (x < 0)
        x = pl->x - pl->r;
    tx = x;
    if (x + 0xB4 > 0x255)
        tx = 0x1A1;
    load_font(2);
    lh = cursor_h + 2;
    yy = y;
    x2 = tx;
    sprintf(buf, dat_0a6250, pl->moon ? dat_0a6240 : dat_0a6248, planet_format_name(planet));
    sub_015b10(x2, yy, 0xA, buf);
    yy += lh;
    x2 = tx;
    y2 = yy;
    if (pl->colony) {
        sprintf(buf, dat_0a6258, colony_find(planet)->percent);
        sub_015b10(tx, yy, 0xE, buf);
        x2 = tx + 0x5C;
        yy += lh;
    }
    y3 = y2 + lh;
    if (pl->dig)
        s = dat_0a6264;
    else {
        d = digsite_find_by_planet(planet);
        if (d < 0 || digsite_test_flag(d, 1))
            goto skip;
        s = dat_0a6268;
    }
    sub_015b10(x2, y2, 0xE, s);
    yy = y3;
skip:
    sprintf(buf, dat_0a6270, pl->resources);
    sub_015b10(tx, yy, 0xA, buf);
    yy += lh;
    sprintf(buf, dat_0a6284, pl->temp_lo, pl->temp_hi);
    sub_015b10(tx, yy, 0xA, buf);
    yy += lh;
    sprintf(buf, dat_0a629c, pl->oxygen);
    sub_015b10(tx, yy, 0xA, buf);
    sprintf(buf, dat_0a62b4, pl->nitrogen);
    sub_015b10(x3 = tx + 0x5C, yy, 0xA, buf);
    yy += lh;
    sprintf(buf, dat_0a62cc, pl->ammonia);
    sub_015b10(tx, yy, 0xA, buf);
    sprintf(buf, dat_0a62e4, pl->methane);
    sub_015b10(x3, yy, 0xA, buf);
}
