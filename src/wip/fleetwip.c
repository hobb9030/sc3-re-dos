/* Fleets, drafts that do not match yet (see fleet.h): fleet_create, fleet_enter_system,
   fleet_set_destination, the searches by planet, fleet_update_all (movement and following),
   fleet_meet, the automatic battle (fleet_transfer_ships and fleet_arrive matched together:
   src/fltarriv.c, 30.11). fleet_get_side is in fltside.c, load_chunk_flee in
   fltload.c. fleet_create: temporaries in esi where the original has ebx; permute.py and
   loop/memset/declaration forms did not help.
   Tried (rewrite round, 24.11): battle_autoresolve matched: `unsigned char v` (the matrix
   cell) fixes the row/column registers, then the declaration order fixes the a/b slots.
   battle_duel_round 21 -> 9: `crew[i] = crew[i] - (dmg < crew[i] ? dmg : crew[i])` moves a/b
   to esi/edi; left: the original takes &crew[i] once (lea ecx) and the row index register of
   the second matrix cell; explicit pointer p forms, ?: orders, unsigned char cell temps, 120
   declaration orders - no gain. fleet_set_destination 11 -> 8: `fixdiv(...) + world_time`
   and `ty <<= 16` before `tx <<= 16` (permute.py); left: `world_time + x` computed in eax and
   the schedule of the arguments around fleet_get_speed; 100 declaration orders, shifts in the
   branches - no gain. fleet_create: `i == fleet_max`, while loop, realloc/memset forms, p in
   the if, char side, permute.py 8 rounds - no gain. fleet_transfer_ships matches; its
   differences are the jump table of fleet_arrive.
   Rewrite round (24.11, wave 3): fleet_update_all matches - f->target read once into a local
   tgt (the original keeps it in ecx, reuses tgt*30h in ebp for the second &fleet_array[tgt],
   and passes it to fleet_meet), both abs() into locals before the compares, `int tx, y, x,
   speed, ...` in that order (slots [esp]..[esp+0Ch]). fleet_meet matches - a second pointer
   g = fb right after sb (the original has fb in eax and edi), the side compares with
   (signed char)2, and the transfer as `n = 25; from = a; to = b; a = b ? a : a; if (a == 0)
   {n = 25; from = b; to = a;} fleet_transfer_ships(from, to, n);` (the `?:` with equal arms is
   the original's dead `test ecx, ecx`; if/else of two calls, `?:` arguments, `(b || !b) &&`
   forms and nested ifs on b do not give it). fleet_arrive 63 -> 54 (--exact; 9 without the
   label shift): `last = enemy = ally = player = -1` (stores right to left) and the declaration
   order f, player, ally, last, enemy; left: f and ally swap slots [esp+8]/[esp+0Ch] (R3 of
   SLOTS.md: different weighted counts, no declaration order of the 120 fixes it) and the
   fleet_array[n] flag stores keep the base in edx where the original keeps n*30h in edx -
   (fleet_array + n), n[fleet_array], flags.w forms compile the same.
   fleet_enter_system 39 (unchanged): the original keeps f in edi (tested) and ebx (stores), s in
   eax/ebp, and converts the short system with `movsx edx, dx; mov eax, edx`; `k = system` into an
   int local with system_get(int) reproduces that call, but g then lands in edx and the first
   return gets its own epilogue (exact 86). Tried: g = f before/after system_get, f = g =,
   no prototype, 24 declaration orders x 3 placements, permute.py 8 rounds - no gain.
   Near-miss round (24.11, batch 4): the flag tests through 16-bit bit-fields (FLAGS16 below)
   match fleet_create, fleet_find_orbiting, fleet_find_next_by_planet and fleet_arrive (the
   8-bit bit-fields of fleet.h keep a byte register free, which pushed the loop limit/result
   temps into esi/edi); fleet_find_next_docked then matches with the parameter as the loop
   variable (`for (i++; ...)`, as fleet_find_next_by_planet). battle_duel_round matches (the
   nop after it is the alignment before save_chunk_flee): `crew[i] -= dmg < crew[i] ? dmg :
   crew[i]` (lea of &crew[i] once) and the declarations dmg, crew, power, i (search.py).
   fleet_set_destination stays 8: `world_time + x` forms (also through t/k/speed/dist
   locals, chained with depart) and tx/ty shift orders/places - none better.
   fleet.h itself cannot take 16-bit bit-fields: fleet_update_all (fltupd.c) goes 2 -> 63. */
#include <stdlib.h>
#include <string.h>
#include "../fleet.h"

/* The original tests and sets these flags through 16-bit bit-fields (`test byte ptr [m], imm`
   with ecx left free for the loop limit: the 8-bit bit-fields of fleet.h make wcc386 keep a
   byte register free and push the temporaries into esi/edi); fleet_update_all and fleet_meet
   (matched) use the 8-bit ones. */
union fleet_flags16 {
    unsigned short w;
    struct {
        unsigned short b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1;
        unsigned short orbiting : 1;    /* 0x0020 */
        unsigned short moving : 1;      /* 0x0040 */
        unsigned short at_planet : 1;   /* 0x0080 */
        unsigned short h0 : 7;
        unsigned short used : 1;        /* 0x8000 */
    } b;
};
#define FLAGS16(f) (((union fleet_flags16 *)&(f).flags)->b)

char fleet_enter_system(int n, short system)
{
    struct fleet *f;
    struct fleet_system *s;

    f = fleet_get(n);
    s = system_get(system);
    if (!f || !s)
        return 0;
    if (fleet_hook_a && !fleet_hook_a(n))
        return 0;
    f->planet = -1;
    f->target = -1;
    f->system = system;
    FLAGS16(*f).moving = 0;
    FLAGS16(*f).at_planet = 0;
    f->x = s->gx << 16;
    f->y = s->gy << 16;
    if (f->side == (signed char)2 && system == current_system) {
        interface_set_mode(2, 1);
        play_sfx(0xF14, 1, 0);
    }
    if (fleet_hook_b)
        fleet_hook_b(n, system);
    return 1;
}

void fleet_set_destination(int n, short planet)
{
    struct fleet *f;
    struct fleet_planet *p;
    struct fleet_system *s;
    int x, y, ty, tx, speed, dist, k;

    f = fleet_get(n);
    if (!f)
        return;
    if (FLAGS16(*f).at_planet) {
        p = planet_get(f->planet);
        x = f->x = p->gx << 16;
        y = f->y = p->gy << 16;
        if (n == 0)
            galaxy_post_refresh();
    } else {
        x = f->x;
        y = f->y;
    }
    f->target = -1;
    FLAGS16(*f).moving = 1;
    FLAGS16(*f).at_planet = 0;
    f->planet = planet;
    if (planet == -1) {
        s = system_get(f->system);
        tx = s->gx;
        ty = s->gy;
    } else {
        p = planet_get(planet);
        tx = p->gx;
        ty = p->gy;
    }
    ty <<= 16;
    tx <<= 16;
    speed = fleet_get_speed(n);
    dist = vec_length(x, y, tx, ty);
    if (dist == 0)
        k = 0x10000;
    else
        k = fixdiv(speed, dist);
    f->dx = fixmul(tx - x, k);
    f->dy = fixmul(ty - y, k);
    f->arrive = fixdiv(dist, speed) + world_time;
    f->depart = world_time;
}
