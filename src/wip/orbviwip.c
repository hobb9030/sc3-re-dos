/* The orbit view, drafts: orbit_view_build_widgets (0x1B490: the original indexes the cargo and
   crew lists by n - 3 and n - 0x11 where ours folds them into the induction variable of the top
   row), orbit_view_build_lists, orbit_view_scroll_cargo, orbit_view_refresh_crew_items,
   orbit_view_refresh_ship_slots, orbit_view_refresh_colony_markers (logic written; loops,
   registers and the clamping macros differ).
   Rewrite round, 24.11: orbit_view_build_widgets matches - one int index `j` for the three lists
   (`j = n` for the top row too: with several definitions it is no induction variable, only
   the top row gets one), and the dig-site widget stores x2 before y2.
   Rewrite round 3, 24.11: orbit_view_scroll_cargo matches (155 -> 0): one `short o` for all
   three loops (`(unsigned)o < 14` for the fixed ones, `o < cap` for the objects; a separate
   index changes the registers of everything), `short n` with `n >= 0 && (unsigned)n < 14`,
   `w = o + 3` taken before the item is read, `id == (signed char)-1`.
   orbit_view_refresh_crew_items matches (36 -> 0): the widget loop is a `do ... while (++n <
   17)` (with `for` the tail-merged widget2_set_picture call gets an alignment), three calls in
   each arm (merged by the compiler), `o == (signed char)-1`; the clearing loop runs on `n`.
   orbit_view_refresh_ship_slots 86 -> 47: `n = colony_has_facility(); row++;` inside the
   `++n == 17` block with the `row == 2` test, do/while over the fleets, widget number
   `row * 17 + i + 0x22`. Left: the clearing loop's two induction registers swapped, the
   original loads 0x4A/-1 into registers for the row 1 stores (also in build_lists), the
   widget loop's induction variables in other stack slots. Tried: `n = row*17 + 0x22` before
   the inner loop / in the for, other orders of the sum (worse). Then 47 -> 41: the clearing
   loop stores fleet before object (this gives the original's induction registers, though the
   original stores the object first and the fleet through the already advanced pointer; the
   chained `fleet = object = -1` is worse, 93).
   orbit_view_refresh_colony_markers 66 -> 7: `short y` (with `int y`, wherever declared,
   the colony widget pointer leaves eax and c moves to ebp; 1500 declaration orders do not
   help); left: `mov ax,[esi+4]; movsx edx,ax` where the original has one movsx (no y: ds->y
   is read twice; tried a separate colony widget pointer, a clamp through a local, an inner
   block declaration, y reusing `none`).
   orbit_view_build_lists stays 109: in the original `cap` lives on the stack (reloaded in
   both object loops) and n/o/row are ebx/edx/ecx; the fresh rewrite with the scroll_cargo
   types (`short` index, `(unsigned)` compares, one `o`) and the ship_slots loop is 136-172
   (cap gets edi); tried 1200 declaration orders, a separate `i` (short/int) for the slot
   clearing loop.
   Rewrite round, wave 4 (24.11): orbit_view_refresh_colony_markers stays 7 (best 6 with
   `none = ds->y - 0x11; w->y1 = none; w->y2 = none + 0x23;` before x2 - not kept, the order
   then differs). An int local holding ds->y (outer or block scope, any name, any store order)
   moves c to ebp and w out of eax everywhere; `int y = ds->y - 0x11` in a block keeps the
   registers but gives `sub` instead of `lea`. Tried also casts, unsigned short, ds->y read
   twice. orbit_view_refresh_ship_slots stays 41: the row-1 stores with 0x4A/-1 in registers
   come from locals (`n = 0x4A; fleet = -1;` gives `mov ecx,4Ah; mov edx,-1` - right shape,
   wrong registers, and moves the widget loop slots: 47-74 for every pair of locals); other
   orders of the widget number sum, swapped if/else arms: no gain; permute.py 8 rounds: none.
   Near round (24.11), orbit_view_refresh_colony_markers: `d` (the dead short) reused for y,
   `w->y2 = (w->y1 = ...) + 0x23`, both y stores from ds->y, int block local holding ds->y - 0x11
   (6 lines, registers right but `sub` and y2 from it), int local/`none` holding ds->y (lea/add
   shape right, but c to ebp: 66-74) - no gain (7 lines). */
#include "../orbview.h"

void orbit_view_build_lists(void)
{
    short cap;
    struct ship *special;
    unsigned short i;
    short o;
    unsigned short n;
    struct object *obj;
    struct race *r;
    short row;
    int fleet;
    struct fleet *f;
    struct ship *s;

    cap = object_capacity();
    special = fleet_find_ship_type3();
    orbit_top_items[0] = 0x47;
    orbit_top_items[1] = 0x48;
    orbit_top_items[2] = 0x36;
    for (i = 0; i < 14; i++)
        orbit_cargo_items[(short)i] = -1;
    n = -orbit_cargo_scroll;
    for (o = 0; o < cap; o++) {
        obj = object_get(o);
        if (obj != 0 && obj->owner == -1 && obj->kind == 1) {
            if ((short)n >= 0 && n < 14)
                orbit_cargo_items[(short)n] = o;
            n++;
        }
    }
    for (i = 0; i < 17; i++)
        orbit_crew_items[(short)i] = -1;
    n = 0;
    for (o = 0; o < cap; o++) {
        obj = object_get(o);
        if (obj != 0 && obj->owner == -1) {
            r = race_get(res_of_object(o));
            if (obj->kind == 2 && r != 0 && r->f2 == 0) {
                if ((short)n >= 0 && n < 17)
                    orbit_crew_items[(short)n] = o;
                n++;
            }
        }
    }
    for (row = 0; row < 2; row++)
        for (o = 0; o < 17; o++) {
            orbit_slot_object[row][o] = -1;
            orbit_slot_fleet[row][o] = -1;
            orbit_slot_ship[row][o] = 0;
        }
    orbit_slot_object[0][0] = 0x1E;
    orbit_slot_fleet[0][0] = 0;
    orbit_slot_ship[0][0] = special;
    if (colony_has_facility(orbit_planet)) {
        orbit_slot_object[1][0] = 0x4A;
        orbit_slot_fleet[1][0] = -1;
        orbit_slot_ship[1][0] = 0;
    }
    n = 1;
    row = 0;
    fleet = 0;
    for (;;) {
        f = fleet_get(fleet);
        if (f != 0 && f->f22 == 0)
            for (s = fleet_ship_next(fleet, 0); s != 0; s = fleet_ship_next(fleet, s)) {
                if (s != special && s->crew > 0) {
                    orbit_slot_object[row][(short)n] = object_kind_of_res(s->type);
                    orbit_slot_fleet[row][(short)n] = fleet;
                    orbit_slot_ship[row][(short)n] = s;
                    if (++n == 17) {
                        row++;
                        n = colony_has_facility(orbit_planet) != 0;
                    }
                    if (row == 2)
                        return;
                }
            }
        fleet = fleet_find_next_by_planet(orbit_planet, fleet);
        if (fleet == -1)
            return;
    }
}

void orbit_view_refresh_ship_slots(void)
{
    struct ship *special;
    int row, i;
    unsigned n;
    int fleet;
    struct fleet *f;
    struct ship *s;
    signed char o;
    struct object *obj;
    unsigned pic;

    special = fleet_find_ship_type3();
    for (row = 0; row < 2; row++)
        for (i = 0; i < 17; i++) {
            orbit_slot_fleet[row][i] = -1;
            orbit_slot_object[row][i] = -1;
            orbit_slot_ship[row][i] = 0;
        }
    orbit_slot_object[0][0] = 0x1E;
    orbit_slot_ship[0][0] = special;
    orbit_slot_fleet[0][0] = 0;
    if (colony_has_facility(orbit_planet)) {
        orbit_slot_ship[1][0] = 0;
        orbit_slot_object[1][0] = 0x4A;
        orbit_slot_fleet[1][0] = -1;
    }
    n = 1;
    row = 0;
    fleet = 0;
    do {
        f = fleet_get(fleet);
        if (f != 0 && f->f22 == 0)
            for (s = fleet_ship_next(fleet, 0); s != 0; s = fleet_ship_next(fleet, s)) {
                if (s != special && s->crew > 0) {
                    orbit_slot_object[row][n] = object_kind_of_res(s->type);
                    orbit_slot_fleet[row][n] = fleet;
                    orbit_slot_ship[row][n] = s;
                    if (++n == 17) {
                        n = colony_has_facility(orbit_planet);
                        row++;
                        if (row == 2)
                            return;
                    }
                }
            }
        fleet = fleet_find_next_by_planet(orbit_planet, fleet);
    } while (fleet != -1);
    for (row = 0; row < 2; row++)
        for (i = 0; i < 17; i++) {
            o = orbit_slot_object[row][i];
            obj = object_get(o);
            pic = orbit_object_count(orbit_slot_fleet[row][i], o);
            if (orbit_slot_object[row][i] == -1) {
                widget2_set_flags(row * 17 + i + 0x22, 2, 1);
                widget2_set_tip(row * 17 + i + 0x22, 0);
                widget2_set_picture(row * 17 + i + 0x22, -1);
            } else {
                widget2_set_flags(row * 17 + i + 0x22, 2, 0);
                widget2_set_tip(row * 17 + i + 0x22, obj->tip);
                widget2_set_picture(row * 17 + i + 0x22, pic);
            }
        }
}

void orbit_view_refresh_colony_markers(void)
{
    struct colony *c;
    short d;
    struct digsite *ds;
    struct widget2 *w;
    int none;
    short y;
    int n;

    c = colony_find(orbit_planet);
    d = digsite_find_by_planet(orbit_planet);
    ds = digsite_get(d);
    n = 0x44;
    if (c != 0) {
        w = widget2_ptr_checked(n);
        w->x1 = MIN(MAX(c->x - 0x11, 0), 0x232);
        w->y1 = MIN(MAX(c->y - 0x11, 0xF0), 0x1BD);
        w->x2 = w->x1 + 0x23;
        w->y2 = w->y1 + 0x23;
        widget2_set_flags(n, 1, 0);
        widget2_set_flags(n, 2, c->side != 0);
        widget2_set_tip(n, orbit_colony_tip);
        none = 0;
        widget2_set_picture(n, race_colony_icon(c->race));
    } else {
        widget2_set_flags(n, 1, 1);
        none = 1;
    }
    widget1_set_flags(3, 2, none);
    n++;
    if (ds != 0) {
        ds->x = MIN(MAX(ds->x, 0x11), 0x244);
        ds->y = MIN(MAX(ds->y, 0x101), 0x1CF);
        if (digsite_test_flag(d, 2) && !digsite_test_flag(d, 1)) {
            w = widget2_ptr_checked(n);
            widget2_set_flags(n, 1, 0);
            widget2_set_flags(n, 2, 0);
            widget2_set_tip(n, orbit_dig_tip);
            w->x1 = ds->x - 0x11;
            y = ds->y;
            w->y1 = y - 0x11;
            w->x2 = w->x1 + 0x23;
            w->y2 = y + 0x12;
            return;
        }
    }
    widget2_set_flags(n, 1, 1);
}
