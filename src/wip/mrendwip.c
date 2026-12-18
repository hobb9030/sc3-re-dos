/* The battle scene, SC3.EXE 0x3F190-0x3F6E2: melee_render_2d_scene - the flat view of a battle.
   The visible range dat_0c198c (world units across the 456-pixel play area) follows the distance
   of the ships: 1250, 2500 or 5000 with sprites at 100, 50 or 25 percent, or with F7 1.5 times
   the distance (1250..5000) at 125000 / range percent; F8 shows the whole arena (10000, 12%).
   Then the stars and every object by its class (f4b): 1 a pixel, 2 a line from its last position
   (drawn only when it moves away from it), 3 and 4 its sprite frame scaled (class 3 flashed in its
   colour), others or a missing frame a 20x20 box; at 100% pixels and lines are drawn 2x2.
   State: 33 lines differ. Found: zoom is a short (then the stores of the range and zoom in the
   branches go through registers and the F8 branch shares its tail with the last one), the larger
   distance is an expression (dx > dy ? dx : dy), the range compared as a short (`(short)1250`),
   the cases in the order 1, 3-4, 2, default (wcc386 keeps the source order), the sprite case
   with its success branch first and a missing frame falling to the box with colour 15, a
   variable for x + 1 in the pixel case. Left: the flash argument of the blit is compared as a
   byte in the original (`mov ah, [esi+4Bh]; cmp ah, 3`), and the registers of the 2x2 lines.
   Tried (rewrite round, 24.11; the draft stays the best, 109 lines --exact): a fresh rewrite
   with x/y/ex/ey/zoom all short and no casts (175); `int`/`long` zoom (185); y/ex/ey short in
   all 7 combinations (>=135); the missing frame as `set_color(0xF); goto box;` with the default
   case `set_color(o->color); box:` - this is what the original's `mov eax, 0Fh; jmp` into the
   call is (a merged tail), but the rest of the function then reallocates (135-168), and 1200
   random declaration orders on top of it give 112; the flash compare with (unsigned char)3,
   (char)3, (short)3 in each call (byte compare appears, but both calls share it or the other
   registers move); x1/x++ forms for the 2x2 lines; permute.py 8 rounds (no gain by --exact).
   The original's slots (top down): ey, ex, y, zoom at -4..-10h, int temps, dx -34h, dy -38h,
   y + 1 at -3Ch; x + 1 stays in edi (x's register) in the 2x2 lines. */
#include "../mship.h"
#include "../surface.h"

#pragma pack(1)
struct sframe {                     /* a frame of a sprite set, 0x1E bytes */
    char pad0[6];
    char used;                      /* +0x06 */
    char pad7;
    struct surface *pics;           /* +0x08: one, or one per facing */
    char pad0c[0x12];
};
struct sprite_set {                 /* 0x17 bytes, see mentity.c */
    char pad0[4];
    unsigned char kind;             /* +0x04: 0x40 = one picture per facing */
    char pad5[9];
    struct sframe *frames;          /* +0x0E */
};
#pragma pack()

extern char dat_0c1979;             /* F8: the whole arena */
extern short dat_0c197e;            /* F7: smooth zoom */
extern short dat_0c1988, dat_0c198a; /* the centre of the view */
extern short dat_0c198c;            /* its range */
extern short dat_0c198e;
extern int graphics_mode;

void melee_camera_center_on_ships(struct mobj *a, struct mobj *b, int *dx, int *dy);
int melee_world_to_screen_x(int x);
int melee_world_to_screen_y(int y);
void melee_invert_play_area(void);
void melee_draw_starfield(short zoom);
struct mobj *melee_object_first(void);
void set_clip_rect(short x1, short y1, short x2, short y2);
int set_color(short c);
int put_pixel(short x, short y, short c);
int draw_line(short x1, short y1, short x2, short y2);
int fill_rect_engine(short x1, short y1, short x2, short y2, short flags);
void melee_blit_sprite_scaled(int flash, void *frame, int x, int y, int a, int b);

void melee_render_2d_scene(struct mobj *a, struct mobj *b)
{
    int dx;
    struct mobj *o;
    short zoom;
    short x1;
    struct sframe *sp;
    int y;
    int ex;
    int ey;
    struct sprite_set *s;
    short x;
    struct surface *f;
    short c;
    int dy;

    if (!dat_0c1979)
        melee_camera_center_on_ships(a, b, &dx, &dy);
    if (dat_0c1979) {
        dat_0c1988 = 5000;
        dat_0c198a = 5000;
        dat_0c198c = 10000;
        zoom = 12;
    } else if (dat_0c197e) {
        dat_0c198c = (short)((dx > dy ? dx : dy) >> 16) * 3 / 2;
        if (dat_0c198c < (short)1250)
            dat_0c198c = 1250;
        else if (dat_0c198c > (short)5000)
            dat_0c198c = 5000;
        zoom = 125000 / dat_0c198c;
    } else {
        dat_0c198c = (dx > dy ? dx : dy) >> 16;
        if (dat_0c198c < (short)1250) {
            dat_0c198c = 1250;
            zoom = 100;
        } else if (dat_0c198c < (short)2500) {
            dat_0c198c = 2500;
            zoom = 50;
        } else {
            dat_0c198c = 5000;
            zoom = 25;
        }
    }
    set_clip_rect(0, 0x18, 0x27F, 0x1DF);
    if (dat_0c198e && graphics_mode == 5)
        melee_invert_play_area();
    melee_draw_starfield(zoom);
    for (o = melee_object_first(); o; o = o ? o->next : 0) {
        if (!o->f4b)
            continue;
        x = (short)(melee_world_to_screen_x(o->old.x) >> 16) * 0x1C8 / dat_0c198c + 0x5C;
        y = (short)(melee_world_to_screen_y(o->old.y) >> 16) * 0x1C8 / dat_0c198c + 0x18;
        switch (o->f4b) {
        case 1:
            if (o->color != 0xFF) {
                put_pixel(x, y, o->color);
                if ((short)zoom == 100) {
                    x1 = x + 1;
                    put_pixel(x1, y, o->color);
                    put_pixel(x, y + 1, o->color);
                    put_pixel(x1, y + 1, o->color);
                }
            }
            break;
        case 3:
        case 4:
            if (x < -0x100 || x > 0x37F || (short)y < -0x100 || (short)y > 0x2DF)
                break;
            s = o->f4c;
            if (s && s->frames && (sp = &s->frames[(signed char)o->frame])->used) {
                if (s->kind == 0x40)
                    f = &sp->pics[(unsigned char)(o->facing + 0x42) / 4];
                else
                    f = sp->pics;
                if (f->w * (short)zoom <= 100 || f->h * (short)zoom <= 100)
                    melee_blit_sprite_scaled((short)(o->f4b == 3 ? o->color : -1), f, x, (short)y, 0x22, 100);
                else
                    melee_blit_sprite_scaled((short)(o->f4b == 3 ? o->color : -1), f, x, (short)y, zoom, 100);
                break;
            }
            c = 0xF;
            goto box;
        case 2:
            set_color(o->color);
            ex = (short)(melee_world_to_screen_x(o->old.x - o->vel.x) >> 16) * 0x1C8 / dat_0c198c + 0x5C;
            ey = (short)(melee_world_to_screen_y(o->old.y - o->vel.y) >> 16) * 0x1C8 / dat_0c198c + 0x18;
            if ((o->vel.x >= 0 ? 1 : -1) != (x - (short)ex >= 0 ? 1 : -1))
                break;
            if ((o->vel.y >= 0 ? 1 : -1) != ((short)y - (short)ey >= 0 ? 1 : -1))
                break;
            draw_line(x, y, ex, ey);
            if ((short)zoom == 100) {
                draw_line(x + 1, y, ex + 1, ey);
                draw_line(x, y + 1, ex, ey + 1);
                draw_line(x + 1, y + 1, ex + 1, ey + 1);
            }
            break;
        default:
            c = o->color;
        box:
            set_color(c);
            set_color(o->color ? o->color : 0xF);
            fill_rect_engine(x - 10, y - 10, x + 10, y + 10, 2);
            break;
        }
    }
}
