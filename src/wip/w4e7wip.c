/* The ninth ship of the weapons module, drafts: sub_04e8f0 (0x4E8F0), sub_04ea20 (0x4EA20).
   sub_04e8f0: ours loads st before the get_color call (scheduled above it), so c lands in al
   instead of bl. permute.py: `unsigned short c` + `st &= ~0x10` after play_sfx gives the right
   structure with word ops (25 exact lines) - but the original's c ops are bytes; volatile st,
   types of st/c and condition forms did not help.
   Tried (rewrite round, 24.11), all 51 lines unchanged: declaration order, the first test as
   `goto fire`, nested ifs for the last test, c in an inner block, a second local for the new
   colour, `c = 0` at the top, get_color called through an int/unsigned/short-returning pointer
   (no-prototype model), class result kept in c (39 exact, same register problem); permute.py
   8 rounds - the same short-c variant. The original's c in bl means something with higher
   priority takes eax/al there (the st & 8 temp); not found. */
#include "../mship.h"

void sub_048c00(struct mobj *o, struct ai *a, int x);
void melee_object_clear_owner(struct mobj *o);

void sub_04e8f0(struct mobj *o)
{
    struct mship *s;
    unsigned short st;
    unsigned char c;

    s = o->owner;
    st = SHIP_STATE(s);
    if (entity_get_class(o) == (char)3) {
        c = entity_get_color(o);
        if ((st & 8) && s->energy >= 10
                || s->special_wait == 0 && ((SHIP_STATE(s) & 0x10) || c != 0)) {
            if (c == 0) {
                c = 0x24;
            } else if (--c < 0x21) {
                entity_set_class(o, 4);
                c = 0;
            }
            entity_set_color(o, c);
            st &= ~0x10;
            s->special_wait = 0;
            play_sfx(s->sfx[2], 1, 0);
        } else if (c != 0) {
            if (++c > 0x24) {
                melee_object_clear_owner(o);
                c = 0;
            }
            entity_set_color(o, c);
        }
    }
    if ((st & 0x10) && s->special_wait == 0 && ship_add_energy(s, -5)) {
        entity_set_color(o, 0x20);
        entity_set_class(o, 3);
        s->special_wait = s->special_reload;
        play_sfx(s->sfx[2], 1, 0);
    }
}

void sub_04ea20(void)
{
}
