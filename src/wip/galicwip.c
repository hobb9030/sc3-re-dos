/* Galaxy map, drafts: galaxy_draw_fuel_icons (0x1FF10). */
#include "../sprite.h"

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
void galaxy_draw_status_icon(int x, int y, struct sprite *icon, short color, int count);

void galaxy_draw_fuel_icons(short star, int x, int y)
{
    int i;
    int n;
    unsigned char color;

    i = 0;
    while (i <= 2 && x <= 0x23A) {
        switch (i) {
        case 0:
            color = 2;
            n = dat_0e1560->resources[2][star];
            break;
        case 1:
            color = 1;
            n = dat_0e1560->resources[1][star];
            break;
        case 2:
            color = 4;
            n = dat_0e1560->resources[0][star];
            break;
        default:
            n = 0;
            break;
        }
        if (n > 0) {
            galaxy_draw_status_icon(x, y, &dat_0e156c, color, n);
            x += 0x1B;
        }
        i++;
    }
}
