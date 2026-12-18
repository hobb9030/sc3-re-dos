/* Galaxy map, SC3.EXE 0x1FA80-0x1FF0F: galaxy_star_status_rows, galaxy_draw_status_icon,
   galaxy_draw_colony_icons, galaxy_draw_artifact_icon, galaxy_draw_ship_icons. */
#include "sprite.h"

struct gm_stats {
    unsigned char colonies[3][0x84][0x1D];      /* +0x0000: by kind, star, race */
    int resources[3][0x84];                     /* +0x2CDC */
    unsigned char artifact[0x84];               /* +0x330C */
};
struct gm_ships {
    unsigned char ships[4][0x84][0x1D];
};

extern struct gm_stats *dat_0e1560;
extern struct gm_ships *dat_0e1564;
extern char dat_0e1cc2, dat_0e1cc5, dat_0e1cc9;     /* the toggles: colonies, ships, resources */
extern struct sprite dat_0e158c[29], dat_0e18f4[29];
extern struct sprite dat_0e156c, dat_0e1c5c;

int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
void draw_sprite_at(struct sprite *s, int x, int y);
void sub_015b60(int n, int x, int y);
int widget1_get_frame(int n);

/* the height of the icon rows of a star */
int galaxy_star_status_rows(short star)
{
    int rows, ships, colonies, res;
    signed char i;

    rows = 0;
    ships = 0;
    colonies = 0;
    res = 0;
    if (dat_0e1cc2) {
        for (i = 0; i < (signed char)0x1D; i++) {
            if (dat_0e1560->colonies[2][star][i] > 0)
                colonies++;
            if (dat_0e1560->colonies[0][star][i] > 0)
                colonies++;
            if (dat_0e1560->colonies[1][star][i] > 0)
                colonies++;
        }
        rows = colonies;
    }
    if (dat_0e1cc5) {
        for (i = 0; i < (signed char)0x1D; i++) {
            if (dat_0e1564->ships[2][star][i] > 0)
                ships++;
            if (dat_0e1564->ships[0][star][i] > 0)
                ships++;
            if (dat_0e1564->ships[1][star][i] > 0)
                ships++;
            if (dat_0e1564->ships[3][star][i] > 0)
                ships++;
        }
        if (ships > rows)
            rows = ships;
    }
    if (dat_0e1cc9) {
        if (dat_0e1560->resources[2][star] > 0)
            res++;
        if (dat_0e1560->resources[0][star] > 0)
            res++;
        if (dat_0e1560->resources[1][star] > 0)
            res++;
        if (rows < res)
            rows = res;
    }
    return rows * 27;
}

void galaxy_draw_status_icon(int x, int y, struct sprite *icon, short color, int count)
{
    set_color(0);
    fill_rect(2, x, y, x + 0x18, y + 0xE);
    draw_sprite_at(icon, x + 1, y + 1);
    set_color(color);
    fill_rect(2, x + 0x14, y + 1, x + 0x17, y + 4);
    sub_015b60(count, x + 0x19, y + 9);
}

void galaxy_draw_colony_icons(short star, int x, int y)
{
    int k, i, n;
    unsigned char color;
    struct sprite *icon;

    for (k = 0; k <= 2; k++) {
        i = 0;
        if (x > 0x23A)
            return;
        for (icon = dat_0e18f4;;) {
            switch (k) {
            case 0:
                n = dat_0e1560->colonies[2][star][i];
                color = 2;
                break;
            case 1:
                n = dat_0e1560->colonies[1][star][i];
                color = 1;
                break;
            case 2:
                n = dat_0e1560->colonies[0][star][i];
                color = 4;
                break;
            default:
                n = 0;
                break;
            }
            if (n > 0) {
                galaxy_draw_status_icon(x, y, icon, color, n);
                x += 0x1B;
            }
            icon++;
            if (++i >= 0x1D)
                break;
            if (x > 0x23A)
                return;
        }
    }
}

void galaxy_draw_artifact_icon(short star, int x, int y)
{
    if (x > 0x23A)
        return;
    galaxy_draw_status_icon(x, y, &dat_0e1c5c, 2, dat_0e1560->artifact[star]);
}

void galaxy_draw_ship_icons(short star, int x, int y)
{
    int k, i, n;
    unsigned char color;
    struct sprite *icon;

    for (k = 0; k <= 3; k++) {
        i = 0;
        if (x > 0x23A)
            return;
        for (icon = dat_0e158c;;) {
            switch (k) {
            case 0:
                n = dat_0e1564->ships[2][star][i];
                color = 2;
                break;
            case 1:
                n = dat_0e1564->ships[1][star][i];
                color = 1;
                break;
            case 2:
                n = dat_0e1564->ships[0][star][i];
                color = 4;
                break;
            case 3:
                n = dat_0e1564->ships[3][star][i];
                color = 5;
                break;
            default:
                n = 0;
                break;
            }
            if (n > 0) {
                galaxy_draw_status_icon(x, y, icon, color, n);
                x += 0x1B;
            }
            icon++;
            if (++i >= 0x1D)
                break;
            if (x > 0x23A)
                return;
        }
    }
}
