/* The third ship of the second weapons module, SC3.EXE 0x52820-0x5287F: sub_052820 (the wreck
   marker). `o->flags &= ~0x10;` after `s = o->owner;`. */
#include "mship.h"

extern struct mobj *dat_0c3470;
extern short dat_0c3456[13], dat_0c3474;
void vec_get(struct mvec *v, int *x, int *y);
void vec_add(struct mvec *v, int x, int y);
void sub_048c00(struct mobj *o, struct ai *a, int x);
void melee_object_free(struct mobj *o);
void sub_0526f0(struct mobj *o);
void sub_052820(struct mobj *o);
extern char dat_0a9c50[], dat_0a9c60[];
int coord_wrap_x(int x);
int coord_wrap_y(int y);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void melee_object_insert_before(struct mobj *o, struct mobj *next);
char sub_050550(struct mobj *o);
char sub_050700(struct mobj *o);
void sub_052880(struct mobj *o);
void sub_052a90(struct mobj *o);
void sub_052be0(struct mobj *o);
unsigned char sub_052590(struct mobj *o, struct mobj **out);
void sub_052560(struct mobj *o);

void sub_052820(struct mobj *o)
{
    struct mship *s;
    struct mobj *e;

    o->life = 1;
    s = o->owner;
    o->flags &= ~0x10;
    if (s->crew == 0) {
        e = s->ent;
        if (e->mass + 1 > 100) {
            o->life = 0;
            o->flags |= 0x10;
            return;
        }
        e->mass = 11;
        s->pre = e->update;
        s->special = e->commit;
        s->weapon = (unsigned char (*)(struct mobj *, struct mobj **))e->on_death;
        o->on_death = sub_0526f0;
    }
}
