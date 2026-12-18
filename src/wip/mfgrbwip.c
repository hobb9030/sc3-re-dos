/* The fleet editor of HyperMelee, SC3.EXE 0x38E80-0x392EF: fleet_ship_slot_grab - taking the
   ship of a fleet slot. With slot >= 0 that slot: the mouse is moved onto it and the ship drawn
   fading; with remove, the ship leaves the fleet (the last one takes its slot) - and the score
   loses the cost of ship class 10, not of the class removed (as in the original). With slot < 0
   the slot nearest to (x, y) is taken if the point is inside its picture: it flashes (with shift
   also the last slot), and with remove the ship leaves the fleet and (with shift) the slots are
   redrawn. The result is the slot, or -1.
   Rewrite round (24.11): 318 -> 88 differing lines (--exact). Found: if (slot < 0) {...} else
   {...} return -1 (layout); dx/dy = abs(...) as int locals (abs computed once, then squared);
   the "class 10" cost is a variable t = 10 also passed to delay_ticks (the original keeps it in
   ebp and indexes with it); in the slot >= 0 branch the class goes in ns (not cls).
   Left: t gets a stack slot plus an ebp copy (original: ebp only, frame 0x14 not 0x18), so all
   slots shift; the remove block of the slot < 0 branch uses load/dec/store instead of
   dec/sub on memory.
   Tried (rewrite round, 24.11): t as d/best/dx/dy/long/unsigned/char/unsigned short/short, t set at
   function top / in the for / before the names load / twice; loop counter i in both branches;
   x = pos.x, y = pos.y; mouse_warp(x, y) (gives the original's 16-bit loads but worse slots);
   search.py --decls (900 orders, best kept) and --lines on the two remove blocks (best kept);
   permute.py 8 rounds: no gain. */
#include "../mfleet.h"

#pragma pack(1)
struct pic {
    char pad[0x10];
    unsigned short w, h;            /* +0x10 */
};
#pragma pack()

void delay_ticks(int n);
void fleet_slots_redraw_all(void);

short fleet_ship_slot_grab(short x, short y, short slot, short remove, short shift)
{
    unsigned best;
    int t;
    unsigned d;
    int dy;
    struct pic *p;
    short cls, i, k, ns;
    int dx;

    if (slot < 0) {
        best = 640000;
        for (i = 0; i < 25; i++) {
            if (melee_names[melee_edit_side][i] >= 0) {
                dx = abs(melee_slot_pos[i].x - x);
                dy = abs(melee_slot_pos[i].y - y);
                d = dx * dx + dy * dy;
                if (d < best) {
                    best = d;
                    ns = i;
                }
            }
        }
        cls = melee_names[melee_edit_side][ns];
        p = get_cached_picture(melee_class_info[cls].sprite, 1);
        x -= melee_slot_pos[ns].x - p->w / 4;
        y -= melee_slot_pos[ns].y - p->h / 4;
        if (x >= 0 && x * 2 <= p->w && y >= 0 && y * 2 <= p->h) {
            if (remove)
                play_sfx(0xF1F, 1, 0);
            fleet_slot_flash(ns);
            if (shift)
                fleet_slot_flash(melee_player[melee_edit_side][0] - 1);
            if (remove) {
                melee_player[melee_edit_side][1 + cls]--;
                melee_player[melee_edit_side][0]--;
                melee_score[melee_edit_side] -= melee_class_info[cls].cost;
                melee_names[melee_edit_side][ns] = melee_names[melee_edit_side][melee_player[melee_edit_side][0]];
                if (interface_is_running()) {
                    melee_rosters[melee_edit_side][ns] = melee_rosters[melee_edit_side][melee_player[melee_edit_side][0]];
                    melee_rosters[melee_edit_side][melee_player[melee_edit_side][0]] = 0;
                }
                melee_names[melee_edit_side][melee_player[melee_edit_side][0]] = -1;
                if (shift) {
                    draw_begin();
                    set_clip_rect(0, 0, 0x255, 0x1DF);
                    set_color(0);
                    fill_rect(2, 0, 0, 0x255, 0x1DF);
                    melee_draw_starfield(0x19);
                    fleet_slots_redraw_all();
                    reset_clip_rect();
                    draw_end();
                }
            }
            return ns;
        }
    } else {
        ns = melee_names[melee_edit_side][slot];
        t = 10;
        mouse_warp(melee_slot_pos[slot].x, melee_slot_pos[slot].y);
        for (k = 0x12; k >= 0; k--) {
            fleet_draw_ship_slot(1, k, ns, slot);
            delay_ticks(t);
        }
        if (remove) {
            melee_player[melee_edit_side][1 + ns]--;
            melee_player[melee_edit_side][0]--;
            melee_score[melee_edit_side] -= melee_class_info[t].cost;
            melee_names[melee_edit_side][slot] = melee_names[melee_edit_side][melee_player[melee_edit_side][0]];
            if (interface_is_running()) {
                melee_rosters[melee_edit_side][ns] = melee_rosters[melee_edit_side][melee_player[melee_edit_side][0]];
                melee_rosters[melee_edit_side][melee_player[melee_edit_side][0]] = 0;
            }
            melee_names[melee_edit_side][melee_player[melee_edit_side][0]] = -1;
        }
        return slot;
    }
    return -1;
}
