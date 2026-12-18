/* Galaxy map, drafts: galaxy_draw_star_info (0x201B0).
   Rewrite round (24.11): 134 -> 92 lines: the products as cc2*cc7, cc3*cc5, cc4*cc6, cc8*cc9
   (the original loads the second operand first), `show = ... ? (char)1 : (char)0` (the
   original's mov al, 1 / xor al, al), `right = x + 8 + text_width(name)`. Left: slots of
   selected/show and of y/right/bottom/shade, and n kept in ebx with the fourth product added
   last (`lea edx, [ebx+eax]`). The original also passes yy as a short (`movsx ebx, cx` before
   each icon call), casts the text colour to short (cwde before set_text_colors) and calls
   sub_015450 with a short last argument; with those three (short yy, short col local, short
   prototype) the local code matches but the allocation flips (95-169 lines over 6 forms).
   Tried: one-expression and mixed forms of n, if/else for show, permute.py 10 rounds from
   both versions (95/96, one offered a reordering that changes behaviour). */

struct gm_stats {
    unsigned char colonies[3][0x84][0x1D];      /* +0x0000: by kind, star, race */
    int resources[3][0x84];                     /* +0x2CDC */
    unsigned char artifact[0x84];               /* +0x330C */
};
struct gm_ships {
    unsigned char ships[4][0x84][0x1D];
};
#pragma pack(1)
struct gm_star {                        /* 6 bytes */
    short x, y, z;
};
struct gm_system {
    char *name;
    char *alt_name;
    unsigned short flags;               /* +0x08 */
};
#pragma pack()

extern short current_system;
extern struct gm_stats *dat_0e1560;
extern struct gm_ships *dat_0e1564;
extern struct gm_star *dat_0e1568;
extern unsigned char dat_0e1cc2, dat_0e1cc3, dat_0e1cc4, dat_0e1cc5, dat_0e1cc6, dat_0e1cc7, dat_0e1cc8,
    dat_0e1cc9, dat_0e1cca;
extern char dat_0b2f32, dat_0b2f40;
extern short dat_0b2f30;
extern int cursor_h;
extern signed char dat_0e1558[];        /* the prefix typed on the map */

char galaxy_toggles_all_off(void);
char system_test_flag(short n, unsigned short flag);
int widget1_get_frame(int n);
char *system_display_name(short n);
struct gm_system *system_get(short n);
int str_prefix_match(signed char *s, signed char *prefix);
int system_distance(short a, short b);
int resource_pool_get(void);
void galaxy_draw_star_info(short star, char all, char selected);
void *load_font(int n);
int text_width(unsigned char *s);
void set_text_colors(int fg, int bg);
void set_text_pos(int x, int y);
void draw_text(unsigned char *s);
int set_color(short c);
int draw_line(short x1, short y1, short x2, short y2);
int galaxy_star_status_rows(short star);
int galaxy_star_depth_color(short n);
int galaxy_star_fuel_color(short n);
void galaxy_draw_colony_icons(short star, int x, int y);
void galaxy_draw_artifact_icon(short star, int x, int y);
void galaxy_draw_ship_icons(short star, int x, int y);
void galaxy_draw_fuel_icons(short star, int x, int y);
void sub_015170(int x1, int x2, int y1, int y2, int level, int step);
void sub_015450(int x1, int x2, int y1, int y2, int add);
void galaxy_star_info_flags(short star, char all);

/* the label of a star: its name and, in a shaded box, the icons of what is known of it */
void galaxy_draw_star_info(short star, char all, char selected)
{
    int n, x, y, w, right, bottom, shade, fc, yy;
    char show;
    char *name;

    if (star == dat_0b2f30 && !selected)
        return;
    galaxy_star_info_flags(star, all);
    n = dat_0e1cc2 * dat_0e1cc7;
    n += dat_0e1cc3 * dat_0e1cc5;
    n += dat_0e1cc4 * dat_0e1cc6;
    n += dat_0e1cc8 * dat_0e1cc9;
    show = n > 0 || selected ? (char)1 : (char)0;
    if (!show && dat_0e1cca)
        return;
    load_font(1);
    name = system_display_name(star);
    x = dat_0e1568[star].x + 5;
    y = dat_0e1568[star].y;
    if (show) {
        w = galaxy_star_status_rows(star) + x + 4;
        right = x + 8 + text_width(name);
        if (w > right)
            right = w;
        bottom = n * 18 + y + 0x11;
        if (selected || dat_0b2f32)
            shade = 7;
        else
            shade = galaxy_star_depth_color(star) / 2;
        sub_015170(x, right, y, bottom, 4, (short)shade);
        set_color(shade + 0x12);
        draw_line(x, y, x, bottom);
        draw_line(x, y, right - 1, y);
    }
    if (dat_0b2f32)
        fc = galaxy_star_fuel_color(star);
    if ((show || !dat_0e1cca) && y + 3 < 0x1DF - cursor_h) {
        set_text_colors(dat_0b2f32 && !show ? fc
                        : selected || dat_0b2f32 ? 0xF : galaxy_star_depth_color(star) + 0x10, -1);
        set_text_pos(x + 3, y + 3);
        draw_text(name);
    }
    load_font(2);
    set_text_colors(0xF, -1);
    yy = y + 0x11;
    if (dat_0e1cc2 && dat_0e1cc7) {
        galaxy_draw_colony_icons(star, x + 3, yy);
        yy += 0x12;
    }
    if (dat_0e1cc4 && dat_0e1560->artifact[star] > 0) {
        galaxy_draw_artifact_icon(star, x + 3, yy);
        yy += 0x12;
    }
    if (dat_0e1cc5 && dat_0e1cc3) {
        galaxy_draw_ship_icons(star, x + 3, yy);
        yy += 0x12;
    }
    if (dat_0e1cc9 && dat_0e1cc8)
        galaxy_draw_fuel_icons(star, x + 3, yy);
    if (show && dat_0b2f32 && !selected)
        sub_015450(x, right, y, bottom, fc == 0xA ? 0x60 : fc == 0xC ? 0x50 : 0x40);
}
