/* The battle scene, SC3.EXE 0x3ED30-0x3EEF2: melee_draw_hud_ships - the top bar of a battle
   (picture 6 at row y): for each player its ship (the two pictures of its class), a box as wide
   as its crew and energy bars, and the icons of the ships waiting in its queue (to the right of
   the first player's box, to the left of the second's). Clears dat_0c2204 (a queue changed).
   State (rewrite round, 24.11): 12 lines differ (--exact; was 130): the stack slots of x and
   top are swapped (original: x at +0Ch, bottom +8, top +4, right +0) and the width is summed
   into eax instead of edx (`add edx, eax` in the original). Found: draw_sprite_at takes ints and
   y is an int parameter (passed on without movsx, kept in ecx; py in ebp), the icon position
   as one `?:` (if/else lets wcc386 strength-reduce j * 7), `(unsigned short)right + 1 + j * 7`,
   top a separate short (`top = y; top += 2;` - permute.py).
   Tried (rewrite round, 24.11): short prototype of draw_sprite_at; x/right/w as short or
   unsigned short (with and without the casts); top/bottom as int; `y += 2` instead of top;
   9 forms of the width (two statements change everything); 1500 random declaration orders
   (search.py: best 12, no better); permute.py 8 rounds.
   Behaviour: equal to the original (eqgen.py, 300 runs, 97% of its instructions, with
   --set melee_paused:1:1:0..0 --set dat_0c21fc:4:2:0..5 --set melee_fleet:4:2:0xC1214..0xC1300).
   Tried (wave 4, 24.11): all-int top/bottom (top then CSEs with py), `y += 2` without top,
   x as short/unsigned short (with and without casts: 27-40 lines), 300 random declaration
   orders with int top/bottom, 3 rounds of hill-climbing over declaration moves/swaps - no gain.
   Note: the original's slots (x +0Ch above the shorts bottom +8, top +4) do not fit the
   size-sorted model if x is an int - maybe x is a split/temporary in the original.
   Near round (24.11): the parameter y reused as x (51), y reused as top (`y += 2`, with short
   or int bottom: 41-44) - worse. */
#include "../mship.h"

#pragma pack(1)
struct melee_class {                /* 0x16 bytes, see mfleet.h */
    unsigned sprite;                /* +0x00 */
    unsigned icon;                  /* +0x04 */
    unsigned hud;                   /* +0x08: the ship in the top bar */
    unsigned hud2;                  /* +0x0C: drawn after its crew bar */
    char pad10[6];
};
#pragma pack()

extern char melee_paused;
extern char dat_0c2204;             /* a queue changed */
extern int dat_0c21fc[2];           /* the length of each queue */
extern int dat_0e5ff0[2][16];       /* the queues */
extern struct mship *melee_fleet[2];
extern struct melee_class melee_class_info[27];

void draw_begin(void);
void draw_end(void);
void *get_cached_picture(unsigned id, unsigned count);
void draw_sprite_at(void *s, int x, int y);
int set_color(short c);
int fill_rect_engine(short x1, short y1, short x2, short y2, short flags);

void melee_draw_hud_ships(int y)
{
    unsigned short i;
    unsigned short j;
    unsigned short xx;
    short bottom;
    int py;
    int w;
    int x;
    int right;
    short top;

    if (!melee_paused) {
        draw_begin();
        draw_sprite_at(get_cached_picture(6, 1), 0, y);
        py = y + 2;
        bottom = y + 0x15;
        top = y;
        top += 2;
        for (i = 0; i < 2; i++) {
            if (melee_fleet[i] && melee_fleet[i]->cls) {
                w = (melee_fleet[i]->max_crew + melee_fleet[i]->max_energy) * 2 + 0x36;
                x = i == 0 ? 0xB : 0x27F - (w + 0xA);
                right = x + w;
                set_color(0);
                fill_rect_engine(x + 1, top, right - 2, bottom, 2);
                draw_sprite_at(get_cached_picture(melee_class_info[melee_fleet[i]->cls - 1].hud, 1), (unsigned short)x, py);
                draw_sprite_at(get_cached_picture(melee_class_info[melee_fleet[i]->cls - 1].hud2, 1),
                               melee_fleet[i]->max_crew * 2 + (unsigned short)x + 0x19, py);
                for (j = 0; j < dat_0c21fc[i]; j++) {
                    xx = i == 0 ? (unsigned short)right + 1 + j * 7 : (unsigned short)x - 0xA - j * 7;
                    draw_sprite_at(get_cached_picture(dat_0e5ff0[i][j], 1), xx, py);
                }
            }
        }
        draw_end();
    }
    dat_0c2204 = 0;
}
