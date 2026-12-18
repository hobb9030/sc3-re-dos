/* The first ship of the second weapons module, drafts: sub_050a70 (0x50A70), sub_050b70
   (0x50B70), sub_051b10 (0x51B10).
   sub_050a70 matches (24.11): the original holds o->next in two registers (eax and esi), so the
   `SHIP_STATE(s) & 0x10` test runs out of registers and goes through a stack slot
   (`mov [esp+20h],edi; xor edi,edi; mov di,[esp+20h]`) - two locals `p = o->next; e = p;`
   (p for the test and the +/-0x10, e for the rest) and the declaration order m, s, e, p.
   The same stack-slot test in sub_04abe0 (chmmrwip.c) likely means one more live register there.
   sub_050b70: the zero stored by the clearing loop is in dh in the original, bl (cnt's register)
   here (2 lines). Tried types of used/cnt/n, declaration orders (search.py), loop forms, casts
   of the 0, where cnt is set; permute.py 10 rounds - no change.
   Near round (24.11): sub_050b70: cnt = 0 at the top (15), a zero char local (2), for/while
   loop forms (9), one variable n for clearing, counting and the result (2) - no gain. */
#include "../mship.h"

extern char dat_0a9bc4[];
char entity_get_sprite_set_idx(struct mobj *o);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
struct mobj *melee_object_last(void);
void melee_object_insert_before(struct mobj *o, struct mobj *next);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_051660(struct mobj *o);
void sub_050a30(struct mobj *o, struct mobj *by, struct hitpt at);

char sub_050b70(struct mobj *o, char flag)
{
    struct mobj *e, *prev;
    char used[12];
    signed char n, cnt;

    n = o->owner->f1c ? 12 : 8;
    while (--n != (signed char)-1)
        used[n] = 0;
    cnt = 0;
    for (e = melee_object_last(); e; e = prev) {
        prev = e ? e->prev : 0;
        if (entity_get_sprite_set_idx(e) == (char)0x3D && (e->flags & 3) == (o->flags & 3) && e->life
                && !(e->flags & 0x410)) {
            if (e->flags & 0x40)
                used[e->wait] = 1;
            if (++cnt == (o->owner->f1c ? 12 : 8))
                prev = 0;
        }
    }
    if (flag) {
        cnt = 0;
        while (used[cnt])
            cnt++;
    }
    return cnt;
}

void sub_051b10(struct mobj *o)
{
    struct mship *s;
    struct mobj *e;

    s = o->owner;
    if (!(o->flags & 8)) {
        if ((SHIP_STATE(s) & 0x10) && (SHIP_STATE(s) & 3) && o->wait == 0)
            o->wait++;
        if ((SHIP_STATE(s) & 0x10) && (SHIP_STATE(s) & 8) && s->weapon_wait == 0)
            s->weapon_wait++;
    } else {
        e = melee_object_new(dat_0a9bc4);
        e->flags = o->flags & 3 | 0x540;
        e->life = 1;
        entity_set_sprite_set(e, 0x3F);
        e->wait2 = 0;
        e->commit = sub_051660;
        e->facing = o->facing;
        e->owner = s;
        melee_object_insert_before(e, o->next);
    }
}
