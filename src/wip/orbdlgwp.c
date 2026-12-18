/* The orbit view, drafts: orbit_open_create_dig (0x1D1B0: crew of the selected race put on a dig
   site, one moved at once) and orbit_open_ship_crew (0x1D8C0: the crew dialog of a ship slot, or
   the starbase upgrades); logic written, the order of the record stores and registers differ.
   Rewrite round 3, 24.11: orbit_open_create_dig matches (77 -> 0): the list index through an
   int local and the item through a char local (`i = e->n - 0x11; id = orbit_crew_items[i];`
   - without them the - 0x11 is folded into the displacement), `count = o->count; if (count
   != 0) {...} else widget2_set_flags(...)` (the big arm first) and `count = o->count` again
   after `++ds->crew`, `min = 1` stored before `value`.
   orbit_open_ship_crew 82 -> 45: the three slot arrays declared one-dimensional here and
   indexed `[r * 17 + k]` (the original computes r*17 by shl/add, not imul 0x22), int crew/max
   with an explicit clamp `v = count + crew; if (v > max) v = max;`. Left: the original does
   not share r*17 + k between the arrays (k stays live in edx, so `ob` goes to a stack slot);
   tried k + r*17, r *= 17 first, mixed forms (no change), 1500 declaration orders (54 at
   best with the 2-D arrays); permute.py only offered type changes that alter behaviour. */
#include "../orbitdlg.h"

struct ev {
    unsigned type;
    int key;
    int n;                          /* +0x08: the widget */
    struct point p;                 /* +0x0C */
};

extern short orbit_crew_items[17];
extern struct gui_group dat_0b2568;
extern struct w2rec dat_0b25b4[3];
extern struct w3rec dat_0b2610[1];
extern struct w5rec dat_0b2638[3];

signed char res_of_object(signed char k);
void orbit_clear_crew_highlight(void);

struct mship {
    signed char type;
    signed char crew;               /* +0x01 */
    char f2;
    unsigned char level;            /* +0x03 */
};

extern short orbit_slot_object[34];
extern int orbit_slot_fleet[34];
extern struct mship *orbit_slot_ship[34];
extern struct gui_group dat_0b2a88;
extern struct w2rec dat_0b2ad4[2];
extern struct w3rec dat_0b2b10[1];
extern struct w5rec dat_0b2b38[2];

signed char res_dispatch(signed char k, int arg);
unsigned orbit_object_count(int fleet, int o);
void orbit_open_starbase_upgrades(struct ev *e);

void orbit_open_ship_crew(struct ev *e)
{
    int r, k;
    signed char ob;
    int fleet;
    struct mship *s;
    struct object *o;
    int count;
    int crew, max, v;

    k = e->n - 0x22;
    r = k / 17;
    k = k % 17;
    ob = orbit_slot_object[r * 17 + k];
    fleet = orbit_slot_fleet[r * 17 + k];
    if (ob == (signed char)0x4A)
        orbit_open_starbase_upgrades(e);
    else if (ob != (signed char)-1) {
        s = orbit_slot_ship[r * 17 + k];
        o = object_get(object_of_kind(s->type));
        count = o->count;
        dat_0b2ad4[0].tip = o->tip;
        dat_0b2b38[0].value = &o->count;
        dat_0b2ad4[0].pic = o->pic;
        o = object_get(ob);
        crew = s->crew;
        max = res_dispatch(s->type, s->level);
        dat_0b2ad4[1].tip = o->tip;
        dat_0b2ad4[1].pic = orbit_object_count(fleet, ob);
        dat_0b2b38[1].value = &s->crew;
        dat_0b2b10[0].value = crew;
        v = count + crew;
        dat_0b2b10[0].min = 1;
        if (v > max)
            v = max;
        dat_0b2b10[0].max = v;
        gui_group_push(&dat_0b2a88, e->p);
        widget2_add_n(dat_0b2ad4, 2);
        widget3_add_n(dat_0b2b10, 1);
        widget5_add_n(dat_0b2b38, 2);
        gui_draw_all();
        orbit_dialog = 6;
        orbit_selected = e->n;
    }
}
