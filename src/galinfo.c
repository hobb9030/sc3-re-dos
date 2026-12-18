/* Galaxy map, SC3.EXE 0x20010-0x201AF: galaxy_star_info_flags. */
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

void galaxy_star_info_flags(short star, char all)
{
    signed char i;

    dat_0e1cc3 = 0;
    dat_0e1cc7 = 0;
    dat_0e1cc6 = 0;
    dat_0e1cc8 = 0;
    dat_0e1cc2 = 0;
    dat_0e1cca = galaxy_toggles_all_off();
    if (!system_test_flag(star, 6))
        return;
    if (all) {
        dat_0e1cc2 = 1;
        dat_0e1cc4 = 1;
        dat_0e1cc5 = 1;
        dat_0e1cc9 = 1;
        dat_0e1cca = 0;
    } else {
        dat_0e1cc2 = widget1_get_frame(2) == 0;
        dat_0e1cc4 = widget1_get_frame(3) == 0;
        dat_0e1cc5 = widget1_get_frame(4) == 0;
        dat_0e1cc9 = widget1_get_frame(5) == 0;
    }
    for (i = 0; i < (signed char)0x1D; i++) {
        if (dat_0e1560->colonies[2][star][i] || dat_0e1560->colonies[0][star][i]
            || dat_0e1560->colonies[1][star][i]) {
            dat_0e1cc7 = 1;
            break;
        }
    }
    if (dat_0e1560->artifact[star])
        dat_0e1cc6 = 1;
    for (i = 0; i < (signed char)0x1D; i++) {
        if (dat_0e1564->ships[2][star][i] || dat_0e1564->ships[0][star][i] || dat_0e1564->ships[1][star][i]
            || dat_0e1564->ships[3][star][i]) {
            dat_0e1cc3 = 1;
            break;
        }
    }
    if (dat_0e1560->resources[2][star] || dat_0e1560->resources[0][star] || dat_0e1560->resources[1][star])
        dat_0e1cc8 = 1;
}
