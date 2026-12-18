/* SC3.EXE 0x47970-0x47D3F: melee_draw_starfield. */
#include "sprite.h"

#pragma pack(1)
struct mcamera {                    /* dat_0c1984 */
    int f0;
    short x, y;                     /* +0x04: the arena point at the centre of the screen */
    short scale;                    /* +0x08 */
};
#pragma pack()

extern struct sprite star_sprite;
extern short star_x[60], star_y[60];
extern struct mcamera dat_0c1984;

void melee_draw_starfield(short zoom)
{
    short top2;
    short top3;
    short left1;
    short y;
    short left2;
    short x;
    short l;
    short cx;
    short cy;
    short bottom2;
    short right1;
    short left3;
    short right2;
    short right3;
    short bottom3;
    short top1;
    short bottom1;
    int i;
    struct surface *f;

    if (zoom > 70)
        l = 0;
    else if (zoom > 40)
        l = 1;
    else
        l = 2;
    cy = dat_0c1984.y;
    cx = dat_0c1984.x;
    f = &star_sprite.frames[l];
    left1 = f->x - 0x140;
    top1 = f->y - 0xF0;
    right1 = left1 + f->w - 1;
    bottom1 = top1 + f->h - 1;
    for (i = 0; i < 20; i++) {
        x = star_x[i] - cx + 5000;
        if (x < (short)-5000)
            x += 10000;
        if (x > (short)5000)
            x -= 10000;
        x = x * 114 / dat_0c1984.scale + 0x140;
        y = star_y[i] - cy + 5000;
        if (y < (short)-5000)
            y += 10000;
        if (y > (short)5000)
            y -= 10000;
        y = y * 114 / dat_0c1984.scale + 0xFE;
        blit_clipped(4, f, 0, 0, x + left1, y + top1, x + right1, y + bottom1);
    }
    l += 3;
    f = &star_sprite.frames[l];
    left2 = f->x - 0x140;
    top2 = f->y - 0xF0;
    right2 = left2 + f->w - 1;
    bottom2 = top2 + f->h - 1;
    for (i = 20; i < 40; i++) {
        x = star_x[i] - cx + 5000;
        if (x < (short)-5000)
            x += 10000;
        if (x > (short)5000)
            x -= 10000;
        x = x * 228 / dat_0c1984.scale + 0x140;
        y = star_y[i] - cy + 5000;
        if (y < (short)-5000)
            y += 10000;
        if (y > (short)5000)
            y -= 10000;
        y = y * 228 / dat_0c1984.scale + 0xFE;
        blit_clipped(4, f, 0, 0, x + left2, y + top2, x + right2, y + bottom2);
    }
    l += 3;
    f = &star_sprite.frames[l];
    left3 = f->x - 0x140;
    top3 = f->y - 0xF0;
    right3 = left3 + f->w - 1;
    bottom3 = top3 + f->h - 1;
    for (i = 40; i < 60; i++) {
        x = star_x[i] - cx + 5000;
        if (x < (short)-5000)
            x += 10000;
        if (x > (short)5000)
            x -= 10000;
        x = x * 456 / dat_0c1984.scale + 0x140;
        y = star_y[i] - cy + 5000;
        if (y < (short)-5000)
            y += 10000;
        if (y > (short)5000)
            y -= 10000;
        y = y * 456 / dat_0c1984.scale + 0xFE;
        blit_clipped(4, f, 0, 0, x + left3, y + top3, x + right3, y + bottom3);
    }
}
