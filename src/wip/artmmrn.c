/* Verbs of the artifacts and devices, SC3.EXE 0x29C30-0x2B52F.

   A verb handler takes a mode: 0 asks whether the verb is available and returns the text of
   its menu entry (or 0), 1 performs it (returns 0). "examine" verbs print a description. */

#include "../artverb.h"

/* Draft: the ship loop keeps the constant 1 (type compare) in cl and stores 0x2A as an
   immediate; ours keeps 0x2A in cl. Tried: casts/types of the three constants, nested ifs,
   continue/while/assignment-in-condition loop forms, unsigned/short/char counter.
   Tried (rewrite round, 24.11): int-typed compares (all constants then go to registers, worse),
   signed char views of type/crew ((signed char *)s), do-while/while inner loops,
   (short)/(int) 0x2A, `(f = fleet_get(i)) != 0`; permute.py 8 rounds: nothing.
   Near round (24.11): all 64 combinations of no cast / (char) / (unsigned char) / (signed char)
   on the constants 1, 0 and 0x2A - 5 lines at best (the same). */

char *artifact_activate_mmrnmhrm_device(unsigned char mode)
{
    struct fleet *f;
    struct ship *s;
    struct colony *c;
    int i;
    short n;

    switch (mode) {
    case 0:
        if (object_is_absent(0x49) && object_is_absent(0x40) && orbit_planet == (short)0x1FD && dat_0b4899)
            return dat_0a73a8;
        return dat_0a73b4;
    case 1:
        object_mark_used(0x49);
        object_mark_used(0x40);
        object_mark_used(0x4B);
        object_mark_used(0x57);
        dat_0b489b = 1;
        text_printf(dat_0a7d88);
        sub_015fd0(0);
        race_dialog_start(1, 0xB6);
        colony_set_rate_all_race(1, 0, 100);
        for (i = 0; i < fleet_count(); i++) {
            f = fleet_get(i);
            if (f) {
                for (s = f->ships; s; s = s->next)
                    if (s->type == (unsigned char)1 && s->state == (unsigned char)0)
                        s->state = 0x2A;
            }
        }
        for (n = 0; n < (short)0x404; n++) {
            c = colony_find(n);
            if (c->side == (char)1)
                c->pop = 200;
        }
        return 0;
    }
    return 0;
}
