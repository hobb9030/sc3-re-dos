/* Battle view, draft: melee_render_iso_scene (0x40810) - the 3D (perspective) view of a battle.
   The play area between rows top and bottom is cleared, the view angle melee_view_angle set to 0xC0,
   the camera centred on the ships; the range dat_0c198c = 5000 - 2333100 / zoom (dat_0e9044)
   and the stars drawn at 25, 50 or 100 percent by that quotient. Every object with a class is
   projected (melee_iso_project) into the list melee_iso_list, which is bubble-sorted by the screen
   row (a step of 2 rows; grid points - class 1, colour 7 - bubble to the front and are drawn
   first); then each is drawn by its class at (cx, cy) + its point with a scale of
   700 * (row / 4 + 122) / zoom limited to 10..400: 1 a pixel (2 or 4 pixels when near), 2 a
   line from its last position, 3 and 4 its sprite frame from the second picture set (sets2, by
   the facing relative to the view; no `used` check, unlike the flat view) - a ship out of the
   play area is marked by a red diamond on its edge, on the line toward the centre - others or a
   missing picture set a 20x20 box.
   State: same size (1922 bytes), 23 bytes differ: the order of 4-byte stack slots (the
   parameters a/b, camx/n, the hoisted count - 1 and count * 8, two spills of the blit
   arguments) and the registers of one compare in the sort (ebx/edx). Declaration order found by
   a greedy search; pairwise swaps, local types, permute.py and variants.py give nothing more.
   Tried (rewrite round, 24.11): all 720 orders of the int locals (no change at all), the sort
   compare in 4 forms, the two blit calls as one call with ?: or with the condition inverted,
   camy before camx.
   Behaviour: equal to the original (150 runs, 98% of its instructions, with a generator of an
   object list near the camera, sprite sets and the star sprite). The parameters cx..bottom are
   short (movsx of their slots) - miso.c and misowip.c declare them int, which gives the same
   calls.
   04.12 (build/v/ss3/tyswp.py, types and declaration order): `unsigned short zoom` (25/50/100),
   `unsigned n`, `long sorted, i`, declarations regrouped: 26 -> 13 lines; eqmelee.py equivalent. */
#include "../mship.h"
#include "../surface.h"

#pragma pack(1)
struct sprite {                     /* 0x1E bytes, see mrescale.c */
    unsigned short magic;
    int f2;
    char used;                      /* +0x06 */
    char f7;
    struct surface *pics;           /* +0x08 */
    struct surface surf;            /* +0x0C */
    char f1d;
};
struct sprite_set {                 /* 0x17 bytes, see mrescale.c */
    char *name;
    unsigned char frames;           /* +0x04: 0x40 = one picture per facing */
    unsigned char count;            /* +0x05 */
    unsigned pic1;                  /* +0x06 */
    unsigned pic2;                  /* +0x0A */
    struct sprite *sets1;           /* +0x0E */
    struct sprite *sets2;           /* +0x12 */
    char used;                      /* +0x16 */
};
struct isoobj {                     /* a projected object, 8 bytes */
    struct mobj *o;
    short x, y;                     /* +0x04 */
};
#pragma pack()

extern unsigned char melee_view_angle;    /* the view angle */
extern short dat_0c1988, dat_0c198a; /* the centre of the view */
extern short dat_0c198c;            /* its range */
extern short dat_0e9044;            /* the zoom */
extern struct isoobj melee_iso_list[];  /* the objects to draw */
extern struct isoobj melee_iso_swap;    /* the swap of the sort */

void melee_camera_center_on_ships(struct mobj *a, struct mobj *b, int *dx, int *dy);
void melee_draw_starfield(short zoom);
void melee_iso_project(int cx, int cy, unsigned char angle, int x, int y, int z, short *sx, short *sy);
void set_clip_rect(short x1, short y1, short x2, short y2);
int set_color(short c);
int put_pixel(short x, short y, short c);
int draw_line(short x1, short y1, short x2, short y2);
int fill_rect_engine(short x1, short y1, short x2, short y2, short flags);
void melee_blit_sprite_scaled(int flash, void *frame, int x, int y, int a, int b);

void melee_render_iso_scene(struct mobj *a, struct mobj *b, short cx, short cy, short top, short bottom)
{
    struct surface *f;
    int count;
    short sx;
    int camx;
    int camy;
    unsigned short zoom;
    long sorted;
    unsigned n;
    struct mobj *o;
    short sy;
    struct sprite *sp;
    short ex;
    short ey;
    struct sprite_set *s;
    short z;
    long i;

    set_clip_rect(1, top + 1, 0x27E, bottom - 1);
    set_color(0);
    fill_rect_engine(1, top + 1, 0x27E, bottom - 1, 2);
    melee_view_angle = 0xC0;
    melee_camera_center_on_ships(a, b, 0, 0);
    camx = dat_0c1988 << 16;
    camy = dat_0c198a << 16;
    dat_0c198c = 0x2399AC / dat_0e9044;
    if (dat_0c198c < 1250)
        zoom = 25;
    else if (dat_0c198c < 2500)
        zoom = 50;
    else
        zoom = 100;
    dat_0c198c = 5000 - dat_0c198c;
    melee_draw_starfield(zoom);
    n = 0;
    for (o = melee_object_first(); o; o = o ? o->next : 0) {
        if (!o->f4b)
            continue;
        melee_iso_project(camx, camy, melee_view_angle, o->old.x, o->old.y, 0, &sx, &sy);
        melee_iso_list[n].o = o;
        melee_iso_list[n].x = sx;
        melee_iso_list[n].y = sy;
        n++;
    }
    count = n;
    /* back to front: a bubble sort by the row */
    do {
        sorted = 1;
        for (i = 0; i < count - 1; i++) {
            if (melee_iso_list[i].o->f4b == (unsigned char)1 && melee_iso_list[i].o->color == 7)
                continue;
            if (melee_iso_list[i + 1].o->f4b != (unsigned char)1 || melee_iso_list[i + 1].o->color != 7)
                if (melee_iso_list[i].y < melee_iso_list[i + 1].y + 2)
                    continue;
            melee_iso_swap = melee_iso_list[i];
            melee_iso_list[i] = melee_iso_list[i + 1];
            melee_iso_list[i + 1] = melee_iso_swap;
            sorted = 0;
        }
    } while (!sorted);
    for (i = 0; i < count; i++) {
        sx = melee_iso_list[i].x;
        sy = melee_iso_list[i].y;
        z = (sy / 4 + 0x7A) * 700 / dat_0e9044;
        o = melee_iso_list[i].o;
        if (z < 10)
            z = 10;
        else if (z > 400)
            z = 400;
        sx += cx;
        sy += cy;
        switch (o->f4b) {
        case 1:
            put_pixel(sx, sy, o->color);
            if (z > 80)
                put_pixel(sx + 1, sy, o->color);
            if (z > 100) {
                put_pixel(sx, sy + 1, o->color);
                put_pixel(sx + 1, sy + 1, o->color);
            }
            break;
        case 3:
        case 4:
            if (sx >= 0 && sx <= 0x27F && sy >= top && sy <= bottom) {
                if (!o->f4c || !((struct sprite_set *)o->f4c)->sets2)
                    goto box;
                sp = &((struct sprite_set *)o->f4c)->sets2[(signed char)o->frame];
                if (((struct sprite_set *)o->f4c)->frames == 0x40)
                    f = &sp->pics[(unsigned char)(o->facing - melee_view_angle + 2) / 4];
                else
                    f = sp->pics;
                if (f->w * z <= 100 || f->h * z <= 100)
                    melee_blit_sprite_scaled((short)(o->f4b == (unsigned char)3 ? o->color : -1), f, sx, sy, 0x22, 100);
                else
                    melee_blit_sprite_scaled((short)(o->f4b == (unsigned char)3 ? o->color : -1), f, sx, sy, z, 100);
                break;
            }
            if (!(o->flags & 4))
                break;
            /* a ship out of the play area: a diamond on its edge */
            if (sx < 0) {
                sy = (cy - sy) * -sx / (cx - sx) + sy;
                sx = 0;
            } else if (sx > 0x27F) {
                sy = (cy - sy) * (sx - 0x27F) / (sx - cx) + sy;
                sx = 0x27F;
            }
            if (sy < top) {
                sx = (cx - sx) * (top - sy) / (cy - sy) + sx;
                sy = top;
            } else if (sy > bottom) {
                sx = (cx - sx) * (sy - bottom) / (sy - cy) + sx;
                sy = bottom;
            }
            put_pixel(sx, sy - 5, 12);
            set_color(12);
            draw_line(sx - 1, sy - 4, sx + 1, sy - 4);
            draw_line(sx - 2, sy - 3, sx + 2, sy - 3);
            draw_line(sx - 3, sy - 2, sx + 3, sy - 2);
            draw_line(sx - 4, sy - 1, sx + 4, sy - 1);
            draw_line(sx - 5, sy, sx + 5, sy);
            draw_line(sx - 4, sy + 1, sx + 4, sy + 1);
            draw_line(sx - 3, sy + 2, sx + 3, sy + 2);
            draw_line(sx - 2, sy + 3, sx + 2, sy + 3);
            draw_line(sx - 1, sy + 4, sx + 1, sy + 4);
            put_pixel(sx, sy + 5, 12);
            break;
        case 2:
            set_color(o->color);
            melee_iso_project(camx, camy, melee_view_angle, o->old.x - o->vel.x, o->old.y - o->vel.y, 0, &ex, &ey);
            ex += cx;
            ey += cy;
            draw_line(sx, sy, ex, ey);
            if (z > 75) {
                draw_line(sx + 1, sy, ex + 1, ey);
                draw_line(sx, sy + 1, ex, ey + 1);
                draw_line(sx + 1, sy + 1, ex + 1, ey + 1);
            }
            break;
        default:
        box:
            set_color(o->color ? o->color : 0xF);
            fill_rect_engine(sx - 10, sy - 10, sx + 10, sy + 10, 2);
            break;
        }
    }
}
