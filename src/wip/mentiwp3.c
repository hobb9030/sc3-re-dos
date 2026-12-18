/* Battle status bars, draft: melee_draw_bar_segments (0x3EBE0; two stack slots of the hoisted
   y + 0x10 of the two loops are swapped - declaration order, k inline, own variables for
   y + 0x10/0x14, `0x10 + y`, 64 forms of k, permute.py did not help). entity_get_sprite_rect
   is in mentity5.c.
   Tried (rewrite round, 24.11): 36 combinations of operand order/casts of y + 0x10/0x14 per
   loop, a second counter or a second k for the second loop (any order), k declared in the loop
   blocks, while forms of either loop - all 2 lines (the swapped slots).
   Near round (24.11): `filled` itself as the second counter (67), `0x10 + y` in the second loop,
   y advanced by 0x10 before the loops (30) - no gain. */
#include "../mship.h"
#include "../sprite.h"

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

void melee_draw_bar_segments(int x, int y, int n, short c1, short c2, int filled)
{
    int i;
    short k;

    set_color(c1);
    for (i = 0; i < filled; i++) {
        k = x + i * 2 + 4;
        fill_rect_engine(k, y + 0x10, k, y + 0x14, 2);
    }
    set_color(c2);
    for (i = filled; i < n; i++) {
        k = x + i * 2 + 4;
        fill_rect_engine(k, y + 0x10, k, y + 0x14, 2);
    }
}
