/* Galaxy map, drafts: galaxy_star_fuel_color (0x1F530), galaxy_draw_target_marker (0x1F5E0),
   galaxy_draw_route_line (0x1F6B0), galaxy_project_stars (0x1F820). galaxy_map_load_icons is in
   galload.c. galaxy_star_fuel_color: `dx = a; dx -= b;` gives the right register but not fewer
   lines; permute.py fails on it ("unknown symbol IF@DATAN2"). galaxy_draw_target_marker: the
   original computes the byte offset n*3*2 before loading the base; every indexing form
   compiles the same.
   Near-miss round (24.11, batch 4): galaxy_star_fuel_color matches with the x difference
   written through dx and the y one twice: `sqrt(dx * dx + Y * Y)` (dx declared after need).
   galaxy_draw_target_marker: `(char *)base + n * sizeof(struct gm_star)` gives the original
   byte offset (lea ebx, [eax + eax]) but reloads n for the call (int/unsigned/short local n,
   casts, k = n * 6 - the scaled form or worse); left at 8.
   galaxy_project_stars (rewrite round, 24.11): 50 -> 36 lines. Fixed a draft bug: the original
   is atan2(gz, gx) (it loads gx first, the intrinsic takes y in st0), the draft had atan2(gx, gz).
   `r = (int)sqrt(...)` into the double gives the __CHP after fsqrt; x as an int local stored
   to the star after; declarations i, s, r, y, x, a. Left: a register rotation (original i in
   ebx, (int)i in edx, s in ecx) and the original passes x through a temp [esp+10h] into its
   slot [esp+14h] (frame 18h, ours 14h). Tried: x unsigned/long/short/float/double, int r,
   all 720 declaration orders (36 or 38). */
#include <math.h>
#include "../sprite.h"

#pragma pack(1)
struct gm_icon_ids {                    /* 0x14 bytes */
    unsigned star;                      /* +0x00 */
    int pad4;
    unsigned big;                       /* +0x08 */
    char padC[8];
};
struct gm_system {
    char *name;                         /* +0x00 */
    char *alt_name;                     /* +0x04: the name once explored */
    unsigned short flags;               /* +0x08: 4 explored */
};
struct gm_star {                        /* 6 bytes */
    short x, y, z;
};
struct gm_system_pos {
    char pad[0xA];
    short gx, gy, gz;                   /* +0x0A: position in the galaxy */
};
#pragma pack()

extern short current_system;
extern struct gm_icon_ids dat_0b38a4[29];
extern struct sprite dat_0e158c[29], dat_0e18f4[29];
extern struct sprite dat_0e156c, dat_0e1c5c, dat_0e1c7c, dat_0e1c9c;
extern char dat_0e1cc2, dat_0e1cc4, dat_0e1cc5, dat_0e1cc9, dat_0b2f32, dat_0e1558, dat_0b2f40;
extern int dat_0b2f2c, dat_0b2f3c;
extern short dat_0b2f30, dat_0e1cba;
extern int dat_0b2f14, dat_0b2f18, dat_0b2f1c, dat_0b2f20, dat_0b2f24, dat_0b2f28;
extern struct gm_star *dat_0e1568;
extern char dat_0a61ac[];               /* "SECTOR" */
extern char dat_0a61b4[];               /* "SECTOR=%d %d %d %d %d %d\n" */
extern char dat_0a61d0[];               /* "%03d PARSECS" */
extern double dat_0a61dd, dat_0a61e5, dat_0a61ed;
extern short dat_0e1550, dat_0e1552, dat_0e1554, dat_0e1556;   /* the route line */
extern short dat_0e1cbe, dat_0e1cc0;    /* the mouse on the map */
extern int dat_0b2f34;                  /* the length of the route */
extern char dat_0b2f38;                 /* a route line is drawn */
extern struct sprite dat_0b2f44, dat_0b2f64;
extern void *dat_0e1564, *dat_0e1560;
extern int cursor_h;

int load_sprite(struct sprite *s, unsigned id);
int ini_get_fallback(char *key, int index, char *out, int outmax);
int sprintf(char *buf, char *fmt, ...);
void ini_delete(char *key);
void ini_set(short at_end, char *line);
void widget1_set_frame(int n, int frame);
int widget1_get_frame(int n);
void *system_get(short n);
int set_color(short c);
int draw_line(short x1, short y1, short x2, short y2);
int resource_pool_get(void);
int system_distance(short a, short b);
void *load_font(int n);
void set_text_colors(int fg, int bg);
void set_text_pos(int x, int y);
int text_width(unsigned char *s);
void draw_text(unsigned char *s);
int set_draw_mode(short mode);

void free(void *p);
void *fleet_tally_ships(void);
void *galaxy_stats_build(void);
struct sprite *get_cached_picture(unsigned id, unsigned count);
void widget1_add_n(void *w, int n);
void widget1_set_flags(int w, int f, int on);
char colony_actions_available(void);
char colony_is_player_active(void);
void gui_draw_all(void);
void gui_shutdown(void);
int read_picture_header(int id);
void sub_015360(void);
void sub_015040(int level, int step);
void set_cursor_arrow(void);
void galaxy_map_redraw(void);
#pragma intrinsic(sqrt, atan2, sin, cos)
void galaxy_draw_star_marker(short x, short y, short color);
void galaxy_draw_range_label(int x, int y, int color);

void galaxy_draw_target_marker(void)
{
    short x, y;
    struct gm_star *s;

    s = &dat_0e1568[dat_0b2f30];
    x = s->x;
    y = s->y;
    galaxy_draw_star_marker(x, y, dat_0b2f32 ? galaxy_star_fuel_color(dat_0b2f30) : 0xF);
}

/* the line from the current system to the target star (or the mouse) and its length */
void galaxy_draw_route_line(void)
{
    int x0, y0, x1, y1, c;

    x1 = dat_0e1cc0;
    if (x1 >= 0x256)
        return;
    x0 = dat_0e1568[current_system].x;
    y0 = dat_0e1568[current_system].y;
    if (dat_0b2f30 == -1) {
        y1 = dat_0e1cbe;
    } else {
        x1 = dat_0e1568[dat_0b2f30].x;
        y1 = dat_0e1568[dat_0b2f30].y;
    }
    dat_0e1552 = y0;
    dat_0e1554 = x1;
    dat_0e1550 = x0;
    dat_0e1556 = y1;
    set_draw_mode(0x80);
    c = galaxy_star_fuel_color(dat_0b2f30);
    set_color(c);
    draw_line(x0, y0, x1, y1);
    set_draw_mode(0);
    dat_0b2f38 = 1;
    galaxy_draw_range_label(x1 + 5, y1 - 6, c);
    if (dat_0b2f30 != -1)
        galaxy_draw_target_marker();
}

/* the stars on the map: the galaxy turned by dat_0b2f3c degrees around its axis */
void galaxy_project_stars(void)
{
    short i;
    struct gm_system_pos *s;
    double r;
    int y;
    int x;
    int a;

    for (i = 0; i < 0x84; i++) {
        s = system_get(i);
        r = (int)sqrt(s->gx * s->gx + s->gz * s->gz);
        a = atan2(s->gz, s->gx) * dat_0a61dd / dat_0a61e5;
        y = s->gy;
        x = cos((dat_0b2f3c + a) * dat_0a61e5 / dat_0a61dd) * r + dat_0a61ed; dat_0e1568[i].x = x;
        dat_0e1568[i].z = sin((dat_0b2f3c + a) * dat_0a61e5 / dat_0a61dd) * r;
        dat_0e1568[i].y = y + 0xF0 - dat_0e1568[i].z / 13;
    }
}
