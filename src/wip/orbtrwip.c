/* The orbit view, drafts: orbit_open_ru_transfer (0x1C2A0: registers of the parameter and the
   colony pointer), orbit_open_crew_transfer (0x1C3F0: logic written; the original reads the
   colony's rate before testing the colony pointer for 0).
   Rewrite round, 24.11: orbit_open_ru_transfer 22 -> 18 (`count = o->count` read first, then the
   tip/pic stores; `max = c->material` before the icon call; `min = 0` before `max += count`).
   Left: the parameter p sits in ecx and max in ebx, the original has p in ebx and max in ecx.
   Tried: all declaration orders, early return / negated condition (worse), max through
   dat_0b1a3c[0].value, `max = c->material + count`, if-form clamp. permute.py cannot run
   (a struct point argument).
   Rewrite round 3, 24.11: orbit_open_crew_transfer 243 -> 48 (fresh from the asm):
   `if (col || dig) { ... } else widget2_set_flags(w, 4, 0);` with `w = 2` first, `col = 1`
   in the then-arm, both arms written with `[n]` indexes (n = 0 is propagated in the colony
   arm), the race through a char local (`k = c->race`), the colony arm stores value, then
   `max = o->count ... max += c->pop`, then min; the dig arm keeps `count` and stores min
   first; `dat_0b1b6c[n++].flags &= ~1` at the end of each arm. Left: the colony arm's max
   (ebp, the original keeps the count in ebp and the sum in ebx - a separate `cnt` is worse),
   min of the dig arm stored from ebx (original: edi after ds dies), and the induction
   variables of the final `for (; n < 2; n++)` loop (all 120 orders of its five statements:
   46 at best, not kept). equiv.py cannot run (struct point argument): checked by reading. */
#include "../orbitdlg.h"

extern struct gui_group dat_0b1994, dat_0b1aa8;
extern struct w2rec dat_0b19e0[3], dat_0b1af4[4];
extern struct w3rec dat_0b1a3c[1], dat_0b1b6c[2];
extern struct w5rec dat_0b1a64[2], dat_0b1bb8[4];
extern char dat_0a60e4[];           /* "Colony and Dig Crew Transfer" */
extern char dat_0a6104[];           /* "Colony Crew Transfer" */
extern char dat_0a611c[];           /* "Dig Crew Transfer" */

void orbit_open_ru_transfer(struct point p)
{
    struct colony *c;
    struct object *o;
    int max;
    int count;

    c = colony_find(orbit_planet);
    if (c != 0 && c->side == 0) {
        o = object_get(0x1E);
        dat_0b19e0[0].tip = o->tip;
        dat_0b19e0[0].pic = o->pic;
        o = object_get(0x47);
        count = o->count;
        dat_0b19e0[1].tip = o->tip;
        dat_0b19e0[1].pic = o->pic;
        dat_0b1a64[0].value = &o->count;
        dat_0b19e0[2].tip = orbit_colony_tip;
        max = c->material;
        dat_0b19e0[2].pic = race_colony_icon(c->race);
        dat_0b1a64[1].value = &c->material;
        dat_0b1a3c[0].value = max;
        dat_0b1a3c[0].min = 0;
        max += count;
        dat_0b1a3c[0].max = colony_apply_rate7(orbit_planet) < max ? colony_apply_rate7(orbit_planet) : max;
        gui_group_push(&dat_0b1994, p);
        widget2_add_n(dat_0b19e0, 3);
        widget3_add_n(dat_0b1a3c, 1);
        widget5_add_n(dat_0b1a64, 2);
        gui_draw_all();
        orbit_dialog = 1;
    } else
        widget2_set_flags(0, 4, 0);
}

void orbit_open_crew_transfer(struct point p)
{
    int w;
    struct colony *c;
    short d;
    struct digsite *ds;
    int col, dig;
    int n;
    struct object *o;
    int max;
    int count;
    signed char k;

    w = 2;
    c = colony_find(orbit_planet);
    d = digsite_find_by_planet(orbit_planet);
    ds = digsite_get(d);
    if (c != 0 && c->side == 0)
        col = 1;
    else
        col = 0;
    if (ds != 0 && digsite_test_flag(d, 2) && !digsite_test_flag(d, 1))
        dig = 1;
    else
        dig = 0;
    if (c->rate[0] == 0) {
        c = 0;
        col = 0;
    }
    if (col || dig) {
        dat_0b1aa8.h = (col + dig - 1) * 0x2A + 0x78;
        n = 0;
        if (col) {
            k = c->race;
            o = object_get(object_of_kind(k));
            dat_0b1af4[n].tip = o->tip;
            dat_0b1af4[n].pic = o->pic;
            dat_0b1af4[n].flags &= ~1;
            dat_0b1bb8[n].value = &o->count;
            dat_0b1bb8[n].flags &= ~1;
            max = o->count;
            dat_0b1af4[n + 2].tip = orbit_colony_tip;
            dat_0b1af4[n + 2].pic = race_colony_icon(c->race);
            dat_0b1af4[n + 2].flags &= ~1;
            dat_0b1bb8[n + 2].value = &c->pop;
            dat_0b1bb8[n + 2].flags &= ~1;
            dat_0b1b6c[n].value = c->pop;
            max += c->pop;
            dat_0b1b6c[n].min = 0;
            if (colony_apply_rate0(orbit_planet) < max)
                max = colony_apply_rate0(orbit_planet);
            dat_0b1b6c[n].max = max;
            dat_0b1b6c[n++].flags &= ~1;
        }
        if (dig) {
            k = ds->race;
            o = object_get(object_of_kind(k));
            dat_0b1af4[n].tip = o->tip;
            dat_0b1af4[n].pic = o->pic;
            dat_0b1af4[n].flags &= ~1;
            dat_0b1bb8[n].value = &o->count;
            dat_0b1bb8[n].flags &= ~1;
            count = o->count;
            dat_0b1af4[n + 2].tip = orbit_dig_tip;
            dat_0b1af4[n + 2].pic = race_digsite_icon(ds->race);
            dat_0b1af4[n + 2].flags &= ~1;
            dat_0b1bb8[n + 2].value = &ds->crew;
            dat_0b1bb8[n + 2].flags &= ~1;
            dat_0b1b6c[n].min = 0;
            dat_0b1b6c[n].value = ds->crew;
            max = ds->crew + count;
            if (digsite_rate_max() < max)
                max = digsite_rate_max();
            dat_0b1b6c[n].max = max;
            dat_0b1b6c[n++].flags &= ~1;
        }
        if (col && dig)
            dat_0b1aa8.title = dat_0a60e4;
        else if (col && !dig)
            dat_0b1aa8.title = dat_0a6104;
        else
            dat_0b1aa8.title = dat_0a611c;
        for (; n < 2; n++) {
            dat_0b1af4[n].flags |= 1;
            dat_0b1bb8[n].flags |= 1;
            dat_0b1b6c[n].flags |= 1;
            dat_0b1bb8[n + 2].flags |= 1;
            dat_0b1af4[n + 2].flags |= 1;
        }
        gui_group_push(&dat_0b1aa8, p);
        widget2_add_n(dat_0b1af4, 4);
        widget3_add_n(dat_0b1b6c, 2);
        widget5_add_n(dat_0b1bb8, 4);
        gui_draw_all();
        orbit_dialog = 3;
        orbit_selected = w;
    } else
        widget2_set_flags(w, 4, 0);
}
