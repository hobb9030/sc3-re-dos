/* Galaxy map, SC3.EXE 0x1FFD0-0x2000F: galaxy_toggles_all_off. */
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

char galaxy_toggles_all_off(void)
{
    if (!widget1_get_frame(2) || !widget1_get_frame(3) || !widget1_get_frame(4) || !widget1_get_frame(5))
        return 1;
    return 0;
}
