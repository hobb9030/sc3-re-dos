/* Battle objects and the status bars, SC3.EXE 0x3ECB0-0x3ED2F: melee_draw_player_crew_bar. */
#include "mship.h"
#include "sprite.h"

#pragma pack(1)
struct sprite_set {                 /* 0x17 bytes, see mentity.c */
    char pad0[4];
    unsigned char kind;             /* +0x04: 0x40 = one frame per facing */
    unsigned char count;            /* +0x05 */
    char pad6[8];
    struct sprite *frames;          /* +0x0E */
};

struct srect {
    short x0, y0, x1, y1;
};
#pragma pack()

extern struct mship *melee_fleet[2];

int set_color(short c);
void fill_rect_engine(short x0, short y0, short x1, short y1, unsigned mode);
void melee_draw_bar_segments(int x, int y, int n, short c1, short c2, int filled);

void melee_draw_player_crew_bar(unsigned short p)
{
    struct mship *s;
    int x;

    s = melee_fleet[p];
    if (p == 0)
        x = 0x1D;
    else
        x = 0x27F - ((s->max_crew + s->max_energy) * 2 + 0x2E);
    if (s && s->cls) {
        melee_draw_bar_segments(x, 0, s->max_crew, 10, 6, s->crew);
        melee_draw_bar_segments(s->max_crew * 2 + x + 0x1D, 0, s->max_energy, 12, 0x1D, s->energy);
    }
}
