/* Galaxy map, drafts: galaxy_map_redraw (0x206D0).
   From SC3.EXE 0x206D0-0x20B8B: drawing the map (the stars by depth or by the fuel to reach them,
   the labels, the target, the route, the compass), turning it every frame, the name filter
   typed on the keyboard.
   Rewrite round (24.11): 55 -> 31 lines (from permute.py): in the first loop `c = ...; c += 0x10;`
   and `(int)f & 1` rearrange the whole register/slot allocation (Shell-sort instability, see
   SLOTS.md) to the original's in both loops; left: that first test compiles to `test al, 1`
   where the original has `xor ah, ah; and al, 1; and eax, 0FFFFh`, and the second loop's marker
   call (the original folds idx into the base, edx = base + ebp, and loads y first).
   replace_color_rect really takes int x (gfxrect.c; the original has no cwde) but with that
   prototype the allocation flips again (43-79 lines over 8 forms of the two tests and of c).
   Tried: separate flag variables for the two loops (also inner-block), int f, the (int)/
   (unsigned)/(short)/(long) casts and 1u forms. */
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

void galaxy_map_redraw(void)
{
    short i, c;
    unsigned short f;
    int fuel, d;

    galaxy_restore_route_line();
    set_clip_rect(0, 0, 0x255, 0x1DF);
    dat_0b2f40 = widget1_get_frame(1);
    set_color(0x53);
    fill_rect_engine(0, 0, 0x255, 0x1DF, 2);
    if (!dat_0b2f32) {
        for (i = 0; i < 0x84; i++) {
            f = system_get(i)->flags;
            if (!((int)f & 1)) {
                c = galaxy_star_depth_color(i);
                c += 0x10;
                put_pixel(dat_0e1568[i].x, dat_0e1568[i].y, c);
                if (f & 2)
                    galaxy_draw_star_marker(dat_0e1568[i].x, dat_0e1568[i].y, c);
            }
        }
        galaxy_draw_star_labels(0);
    } else {
        fuel = resource_pool_get();
        galaxy_draw_star_labels(2);
        draw_circle_tinted(2, dat_0e1568[current_system].x, dat_0e1568[current_system].y, fuel / 40, 0x30, 0xC);
        draw_circle_tinted(2, dat_0e1568[current_system].x, dat_0e1568[current_system].y, fuel / 80, 0x10, 0xA);
        for (i = 0; i < 0x84; i++) {
            f = system_get(i)->flags;
            if (!(f & 1)) {
                d = system_distance(current_system, i) * 40;
                if (d * 2 < fuel)
                    c = 0xA;
                else if (d < fuel)
                    c = 0xC;
                else
                    c = 0x5F;
                put_pixel(dat_0e1568[i].x, dat_0e1568[i].y, c);
                if (f & 2)
                    galaxy_draw_star_marker(dat_0e1568[i].x, dat_0e1568[i].y, c);
            }
        }
        galaxy_draw_star_labels(1);
    }
    if (dat_0b2f30 != -1) {
        galaxy_draw_star_info(dat_0b2f30, 1, 1);
        galaxy_draw_target_marker();
    }
    if (dat_0b2f32) {
        galaxy_erase_route_line();
        galaxy_draw_route_line();
    }
    set_clip_rect(0, 0, 0x27F, 0x1DF);
    draw_sprite_at(&dat_0e1c7c, dat_0e1568[current_system].x - 6, dat_0e1568[current_system].y - 6);
    draw_sprite_at(&dat_0e1c9c, 0x25A, 0x28);
    replace_color_rect(dat_0b2f3c * 34 / 360 + 0x25A, 0x28, 3, 4, 0x4A, 0xC);
    set_color(0);
    fill_rect(2, 0x259, 0x55, 0x27B, 0x5D);
    load_font(2);
    sub_015b10(0x25C, 0x56, 0xC, dat_0e1558);
}
