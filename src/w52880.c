/* The third ship of the second weapons module, SC3.EXE 0x52880-0x528BF: sub_052880. */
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

void sub_052880(struct mobj *o)
{
    unsigned char c;

    c = entity_get_color(o);
    if (c != 0x1D) {
        o->life = 1;
        entity_set_color(o, c + 1);
        o->flags &= ~0x30;
        o->flags |= 0x20;
    }
}
