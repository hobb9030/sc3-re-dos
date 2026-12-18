/* Colonies, SC3.EXE 0x2E870-0x2E97F: colony_pick_action - the action a colony takes next
   (`lvl` is assigned before `max` in the first test, the cost goes into a local before
   `* 3 / 4`). */
#include <stdlib.h>
#include <string.h>
#include "colony.h"

int colony_pick_action(struct colony *c)
{
    int lvl, max, i, best, bp, n;

    lvl = c->level[0];
    max = build_table[0].max;
    n = colony_build_cost(c, 0);
    if (c->pop > n * 3 / 4 && lvl < max)
        return 0;
    lvl = c->level[7];
    max = build_table[7].max;
    if (colony_build_cost(c, 7) * 3 / 4 < c->material && lvl < max)
        return 7;
    max = build_table[4].max;
    lvl = c->level[4];
    if (colony_build_cost(c, 4) * 3 / 4 < c->ru && lvl < max)
        return 4;
    best = -1;
    bp = 0;
    for (i = 0; i <= 12; i++)
        if (c->level[i] < build_table[i].max && c->prio[i] > bp) {
            bp = c->prio[i];
            best = i;
        }
    return best;
}
