/* Colonies, drafts (see colony.h): colonies_free (0x2D7D0, matches but the jump table of
   colony_create follows it), colony_create (0x2D820: the induction registers of the level/prio
   loop swapped), colony_find (0x2D9C0: the original returns through ebx with one shared
   `mov eax,ebx`), colony_pick_action (0x2E870: only the first test differs). colony_can_host_object
   is in colhost.c, colony_production_tick and colony_run_action in colact.c.
   Rewrite round, 24.11: colony_pick_action matches (`lvl` assigned before `max` in the first
   test, the cost in a local `n` before `* 3 / 4`). colony_create 5 -> 4: the switch has a
   `default` storing 0 (the original jumps to that store for i > 8); left: the induction
   registers i*4 (jump table) and i*10 (build_table) are ebx/esi in the original, esi/ebx here.
   Tried: unsigned/short i, a build_entry pointer walk, prio before the switch, while loop,
   declaration order, casts on prio; permute.py 8 rounds: nothing.
   Rewrite round 2, 24.11: colony_create matches - the prio column is read through a separate
   byte offset `off` (0, += sizeof(struct build_entry)) declared after `i`: the original's
   `xor esi,esi` + `[esi+build_table+9]` is a user variable, not wcc386's induction temp; a
   pointer walk gives the right registers but `mov esi,offset build_table`, and
   `((char *)build_table)[i * 10 + 9]` keeps the induction registers swapped. colonies_free +
   colony_create can leave wip together (split.py run 1). colony_find not attempted. */
#include <stdlib.h>
#include <string.h>
#include "../colony.h"

struct colony *colony_find(short planet)
{
    int i;
    struct colony *c;

    if (planet >= 0)
        for (i = 0; i < colony_count; i++)
            if (planet == colony_list[i].planet) {
                c = &colony_list[i];
                goto done;
            }
    c = 0;
done:
    return c;
}
