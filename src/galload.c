/* Galaxy map, SC3.EXE 0x1EF80-0x1F16F: galaxy_map_load_icons (dat_0b2f30 = -1 stored before
   dat_0e1558 = 0: the byte store then reuses ah with the first zeros). */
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
void galaxy_draw_star_marker(short x, short y, short color);
void galaxy_draw_range_label(int x, int y, int color);

void galaxy_map_load_icons(void)
{
    int i;

    dat_0e1cc2 = 0;
    dat_0e1cc4 = 0;
    dat_0e1cc5 = 0;
    dat_0e1cc9 = 0;
    dat_0b2f2c = 0;
    dat_0b2f32 = 0;
    dat_0b2f3c = 0;
    dat_0b2f30 = -1;
    dat_0e1558 = 0;
    dat_0e1cba = 0;
    for (i = 0; i < 29; i++) {
        dat_0e158c[i] = sprite_init();
        load_sprite(&dat_0e158c[i], dat_0b38a4[i].star);
        dat_0e18f4[i] = sprite_init();
        load_sprite(&dat_0e18f4[i], dat_0b38a4[i].big);
    }
    dat_0e156c = sprite_init();
    load_sprite(&dat_0e156c, 0xDC001E);
    dat_0e1c5c = sprite_init();
    load_sprite(&dat_0e1c5c, 0xC80075);
    dat_0e1c7c = sprite_init();
    load_sprite(&dat_0e1c7c, 0xDC0003);
    dat_0e1c9c = sprite_init();
    load_sprite(&dat_0e1c9c, 0xDC0002);
}
