/* Galaxy map, SC3.EXE 0x20A00-0x20A8F: galaxy_map_update - every frame the route under the mouse
   and the map turning. */
#include "sprite.h"

#pragma pack(1)
struct gm_star {                        /* 6 bytes */
    short x, y, z;
};
struct gm_system {
    char *name;
    char *alt_name;
    unsigned short flags;               /* +0x08: 1 hidden, 2 marked */
};
#pragma pack()

extern short current_system, dat_0b2f30, dat_0e1cba, dat_0e1cc0;
extern struct gm_star *dat_0e1568;
extern char dat_0b2f32, dat_0b2f40;
extern int dat_0b2f2c, dat_0b2f3c;
extern char dat_0e1558[];               /* the name filter, up to 8 letters */
extern struct sprite dat_0e1c7c, dat_0e1c9c;

void set_clip_rect(short x1, short y1, short x2, short y2);
int fill_rect_engine(short x1, short y1, short x2, short y2, short flags);
int put_pixel(short x, short y, short c);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
void draw_circle_tinted(int mode, int x, int y, int r, int a, int b);
void replace_color_rect(short x, short y, int w, int h, char from, char to);
void sub_015b10(int x, int y, int color, char *s);
void draw_sprite_at(struct sprite *s, int x, int y);
void *load_font(int n);
int widget1_get_frame(int n);
struct gm_system *system_get(short n);
int system_distance(short a, short b);
int resource_pool_get(void);
int galaxy_star_depth_color(short n);
void galaxy_draw_star_marker(short x, short y, short color);
void galaxy_draw_star_labels(unsigned char mode);
void galaxy_draw_star_info(short star, char all, char selected);
void galaxy_draw_target_marker(void);
void galaxy_draw_route_line(void);
void galaxy_erase_route_line(void);
void galaxy_restore_route_line(void);
void galaxy_project_stars(void);
void hide_mouse_cursor(void);
void set_cursor_arrow(void);
char *system_display_name(short n);
int str_prefix_match(char *s, char *prefix);
int tolower(int c);
int toupper(int c);

void galaxy_map_redraw(void);

/* every frame: the route under the mouse, the map turning unless stopped */
void galaxy_map_update(void)
{
    if (dat_0b2f32) {
        galaxy_restore_route_line();
        if (dat_0e1cc0 < 0x256) {
            hide_mouse_cursor();
            galaxy_draw_route_line();
        } else {
            set_cursor_arrow();
        }
    }
    if (!dat_0b2f32 && !widget1_get_frame(0)) {
        dat_0b2f3c = (dat_0b2f3c + 1) % 360;
        galaxy_project_stars();
        dat_0b2f2c = 1;
    }
    if (dat_0b2f2c) {
        galaxy_map_redraw();
        dat_0b2f2c = 0;
    }
}
