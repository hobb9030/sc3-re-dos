/* The system view, drafts: system_view_pick_planet (0x21C40), system_view_pick_radar_fleet
   (0x21CB0), system_view_pick_radar_planet (0x21D60).
   system_view_pick_planet: the original keeps s->first in dx and copies it to p (ebx)
   for the loop; a separate first variable (short/int/unsigned short) and the forms of
   last tried in a batch do not give it.
   system_view_pick_radar_planet matches (rewrite round, 24.11): both abs() into locals dx, dy
   before the two compares (that spills mx to [esp] as the original), declarations one per line
   in the order mx, my, i, dx, dy, pl.
   Near round (24.11): a separate `first` (short/int, 3 declaration orders) x 4 forms of last x
   2 loop starts, a while form - the compiler always merges first and p (best 5 = current). */
#include <stdlib.h>

#pragma pack(1)
struct sv_system {
    char pad[0x10];
    short count;                        /* +0x10: planets */
    short pad12;
    short first;                        /* +0x14 */
};
struct sv_planet {
    char pad[0x1C];
    short x, y, r;                      /* +0x1C: on the screen */
    short rx, ry;                       /* +0x22: on the radar */
};
struct sv_fleet {
    short system;                       /* +0x00 */
    char pad2[8];
    int x, y;                           /* +0x0A: 16.16 */
};
#pragma pack()

extern short current_system, dat_0e280a, dat_0e280c, dat_0e280e, dat_0b31ce;
extern char dat_0e2818, dat_0e2819, dat_0e281b, dat_0e281c, dat_0e281f;
extern int dat_0e23fc, dat_0e23d8[];

int mouse_get_state(short *px, short *py);
struct sv_system *system_get(short n);
struct sv_planet *planet_get(short n);
int fleet_count(void);
struct sv_fleet *fleet_get(int n);
char fleet_test_flag(int n, unsigned short flag);
void play_sfx(short n, int loops, void *eos);
void sfx_stop(short n);

void system_view_pick_planet(void)
{
    struct sv_system *s;
    struct sv_planet *pl;
    short p, last;
    int x, y, r;

    s = system_get(current_system);
    p = s->first;
    last = s->count + p - 1;
    for (; p <= last; p++) {
        pl = planet_get(p);
        x = pl->x;
        y = pl->y;
        r = pl->r;
        if (abs(dat_0e280c - x) <= r && abs(dat_0e280a - y) <= r) {
            dat_0e280e = p;
            break;
        }
    }
}

int system_view_pick_radar_fleet(void)
{
    int found, w, i, x, y;
    struct sv_fleet *f;

    found = -1;
    w = 0x10;
    for (i = 0; i < fleet_count(); i++) {
        f = fleet_get(i);
        if (f && current_system == f->system) {
            x = (short)(f->x >> 16);
            y = (short)(f->y >> 16) + 0x169;
            if (dat_0e280c >= x + 0x73 && dat_0e280c <= x + 0x76 + w && dat_0e280a >= y - 2 && dat_0e280a <= y + 5
                && !fleet_test_flag(i, 0x20)) {
                found = i;
                break;
            }
        }
        w = 0xC;
    }
    return found;
}
