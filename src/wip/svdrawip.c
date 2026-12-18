/* The system view, drafts: planet_screen_box (0x226A0), draw_window_separator (0x22FC0),
   gui_draw_dash_h (0x233B0), gui_draw_dash_v (0x23430).
   draw_window_separator: the stack slots of x1 and y are swapped and y is loaded into
   esi before set_color in the original; int / unsigned short parameters make it worse.
   Tried (rewrite round, 24.11): a local copy of y (int/short, first stage or all three),
   unused locals, permute.py 8 rounds - no gain.
   planet_screen_box matches (near round, 24.11): stores in the order x1, y1, x2, y2 (wcc386
   schedules them as x1, x2, y1, y2); standalone (a file of its own matches), it lies between
   svdraw.c and svdraw2.c.
   draw_window_separator, tried (near round, 24.11): K&R definitions with four declaration
   orders, a short t per stage, y++ per stage, x3++ per stage, a loop over the stages,
   register/const parameters, set_color without a prototype - no gain (10 lines). */
#include "../sprite.h"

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

/* a bevelled separator: a horizontal line from X1 to X2 at Y and a vertical one at X3 down to Y2 */
void draw_window_separator(short x1, short x2, short x3, short y, short y2)
{
    set_color(0xF);
    draw_line(x1, y, x2, y);
    draw_line(x3, y, x3, y2);
    set_color(7);
    draw_line(x1, y + 1, x2, y + 1);
    draw_line(x3 + 1, y + 1, x3 + 1, y2);
    set_color(8);
    draw_line(x1, y + 2, x2, y + 2);
    draw_line(x3 + 2, y + 2, x3 + 2, y2);
    put_pixel(x3, y + 2, 7);
    put_pixel(x2, y + 2, 7);
}
