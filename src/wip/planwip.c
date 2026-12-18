/* Planets, drafts: planet_ordinal_in_system (0x2B6C0: `first` in esi, the original has ecx;
   types, while, declaration order, permute.py did not help), planet_richest_owner (0x2B830)
   and planet_richest_side (0x2B890): the original sets `best = -1` in esi before the first
   call and stores `who = -1` from cl after it, ours stores from dl before the call (statement
   order, chained =, types, loop forms, permute.py 8 rounds tried). planet_compute_bounds is in
   planbnd.c.
   Tried (near round, 24.11): planet_ordinal_in_system - separate `sys` local, own loop variable,
   continue, k first, `k += !moon`, `first <= n`, pointer local, `flags.w & 0x80`, `== 0`, ?:,
   k as short/unsigned/char and return types char/short/unsigned (header copy): a char k is the
   only thing that gives `first` ecx (but then `inc al`); planet_richest_owner - who/best/pl in
   every order incl. initialisers in the declarations (120 orders), `who = best`, both chained
   forms, before/after the first call, for-init forms; search.py --decls --split with the init
   lines permuted (2880) - still 3 lines. */
#include "../planet.h"

int planet_ordinal_in_system(short n)
{
    short first;
    int k;

    first = system_get_first_planet(planet_get_system(n));
    k = 0;
    for (; n >= first; n--)
        if (!planet_table[n].flags.b.moon)
            k++;
    return k;
}

signed char planet_richest_owner(short sys)
{
    struct planet_colony *c;
    short pl;
    int n, best;
    signed char who;

    best = -1;
    who = -1;
    pl = system_get_first_planet(sys);
    for (n = system_get_planet_count(sys); n > 0; n--) {
        c = colony_find(pl++);
        if (c && c->pop > best) {
            best = c->pop;
            who = c->race;
        }
    }
    return who;
}

signed char planet_richest_side(short sys)
{
    struct planet_colony *c;
    short pl;
    int n, best;
    signed char who;

    best = -1;
    who = -1;
    pl = system_get_first_planet(sys);
    for (n = system_get_planet_count(sys); n >= 0; n--) {
        c = colony_find(pl++);
        if (c && c->pop > best) {
            best = c->pop;
            who = c->side;
        }
    }
    return who;
}
