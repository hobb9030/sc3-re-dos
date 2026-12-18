/* The system view, SC3.EXE 0x233B0-0x234AF: a horizontal and a vertical dashed line (the toggle
   after a = b, found by permute.py). */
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

void gui_draw_dash_h(int len)
{
    int a, b, e;

    if (len >= 0) {
        a = dat_0b3320;
        e = dat_0b3320 + len;
    } else {
        a = dat_0b3320 + len;
        e = dat_0b3320;
    }
    while (a < e) {
        b = a + 3;
        if (b > e)
            b = e;
        if (dat_0b3328) {
            move_to(a, dat_0b3324);
            line_to(b, dat_0b3324);
        }
        a = b;
        dat_0b3328 = !dat_0b3328;
    }
    dat_0b3320 += len;
}

void gui_draw_dash_v(int len)
{
    int a, b, e;

    if (len >= 0) {
        a = dat_0b3324;
        e = dat_0b3324 + len;
    } else {
        a = dat_0b3324 + len;
        e = dat_0b3324;
    }
    while (a < e) {
        b = a + 3;
        if (b > e)
            b = e;
        if (dat_0b3328) {
            move_to(dat_0b3320, a);
            line_to(dat_0b3320, b);
        }
        a = b;
        dat_0b3328 = !dat_0b3328;
    }
    dat_0b3324 += len;
}
