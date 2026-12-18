/* Galaxy map, SC3.EXE 0x1F170-0x1F52F: galaxy_map_free_icons, system_is_navigable,
   galaxy_map_load_toggles, galaxy_map_save_toggles, galaxy_map_apply_toggles,
   galaxy_map_read_toggles, galaxy_star_depth_color, system_display_name, galaxy_draw_star_marker.
   */
#include <math.h>
#include "sprite.h"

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

void galaxy_map_free_icons(void)
{
    int i;

    for (i = 0; i < 29; i++) {
        sprite_free(&dat_0e158c[i]);
        sprite_free(&dat_0e18f4[i]);
    }
    sprite_free(&dat_0e156c);
    sprite_free(&dat_0e1c5c);
    sprite_free(&dat_0e1c7c);
    sprite_free(&dat_0e1c9c);
}

char system_is_navigable(void)
{
    if (current_system != 0x80 && current_system != 0x81 && current_system != 0x82)
        return 1;
    return 0;
}

void galaxy_map_load_toggles(void)
{
    dat_0b2f14 = ini_get_fallback(dat_0a61ac, 1, 0, 0) == 0;
    dat_0b2f18 = ini_get_fallback(dat_0a61ac, 2, 0, 0) == 0;
    dat_0b2f1c = ini_get_fallback(dat_0a61ac, 3, 0, 0) == 0;
    dat_0b2f20 = ini_get_fallback(dat_0a61ac, 4, 0, 0) == 0;
    dat_0b2f24 = ini_get_fallback(dat_0a61ac, 5, 0, 0) == 0;
    dat_0b2f28 = ini_get_fallback(dat_0a61ac, 6, 0, 0) == 0;
}

void galaxy_map_save_toggles(void)
{
    char buf[0x50];

    sprintf(buf, dat_0a61b4, dat_0b2f14 == 0, dat_0b2f18 == 0, dat_0b2f1c == 0, dat_0b2f20 == 0,
            dat_0b2f24 == 0, dat_0b2f28 == 0);
    ini_delete(dat_0a61ac);
    ini_set(1, buf);
}

void galaxy_map_apply_toggles(void)
{
    widget1_set_frame(0, dat_0b2f14);
    widget1_set_frame(1, dat_0b2f18);
    widget1_set_frame(2, dat_0b2f1c);
    widget1_set_frame(3, dat_0b2f20);
    widget1_set_frame(4, dat_0b2f24);
    widget1_set_frame(5, dat_0b2f28);
}

void galaxy_map_read_toggles(void)
{
    dat_0b2f14 = widget1_get_frame(0);
    dat_0b2f18 = widget1_get_frame(1);
    dat_0b2f1c = widget1_get_frame(2);
    dat_0b2f20 = widget1_get_frame(3);
    dat_0b2f24 = widget1_get_frame(4);
    dat_0b2f28 = widget1_get_frame(5);
}

/* nearer stars are brighter: 15 at depth 0 down to 0 at depth 0x109 */
int galaxy_star_depth_color(short n)
{
    if (dat_0e1568[n].z < 0)
        return 0xF;
    return (0x109 - dat_0e1568[n].z) * 15 / 0x109;
}

char *system_display_name(short n)
{
    struct gm_system *s;

    s = (struct gm_system *)system_get(n);
    if (s->alt_name && dat_0b2f40 == (char)1 && (s->flags & 4))
        return s->alt_name;
    return s->name;
}

void galaxy_draw_star_marker(short x, short y, short color)
{
    set_color(color);
    draw_line(x - 1, y, x + 1, y);
    draw_line(x, y - 1, x, y + 1);
}
