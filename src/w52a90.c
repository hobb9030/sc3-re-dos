/* The third ship of the second weapons module, SC3.EXE 0x52A90-0x52CAF: sub_052a90, sub_052be0,
   sub_052c60, sub_052c70, sub_052ca0. */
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
void sub_0528c0(struct mobj *o);

void sub_052a90(struct mobj *o)
{
    struct mship *s;
    unsigned char save, d;
    short i;

    s = o->owner;
    if (o->flags & 8) {
        if ((unsigned)melee_rand(1) / 0x147 <= 0x32) {
            dat_0c3470 = melee_object_new(dat_0a9c60);
            dat_0c3470->flags = o->flags & 3 | 0x540;
            dat_0c3470->life = 1;
            dat_0c3470->on_death = sub_052820;
            dat_0c3470->owner = s;
            melee_object_insert_before(dat_0c3470, melee_object_first());
        }
        if (!o->f43) {
            s->pre = 0;
        } else {
            play_sfx(0xEAD, 1, 0);
            o->life = 12;
            entity_set_class(o, 0);
            o->flags |= 0x460;
            save = o->facing;
            vec_zero(&o->vel);
            for (i = 0, d = 0x20; i < 4; i++) {
                o->facing = save + d;
                d += 0x40;
                sub_0528c0(o);
            }
            o->facing = save;
        }
    }
    if (s->pre) {
        s->flags &= 0xE0;
        if (o->life == 1) {
            entity_set_class(o, 4);
            entity_set_sprite_set(o, 0x45);
            o->flags &= 0xFB9F;
            o->flags |= 0x20;
            s->pre = 0;
            melee_draw_player_crew_bar((o->flags & 2) >> 1);
        }
    }
}

void sub_052be0(struct mobj *o)
{
    struct mship *s;
    short n;

    s = o->owner;
    if (s->special_reload) {
        s->special_reload--;
        return;
    }
    if ((SHIP_STATE(s) & 0x10) && s->energy < s->max_energy) {
        do
            n = dat_0c3456[(unsigned)melee_rand(1) % 13];
        while (n == dat_0c3474);
        dat_0c3474 = n;
        play_sfx(n, 1, 0);
        ship_add_energy(s, 2);
        s->special_reload = 0x10;
    }
}

signed char sub_052c60(char a)
{
    return a ? 0x10 : 8;
}

void sub_052c70(struct mobj *o)
{
    o->owner->pad21 = 1;
    o->owner->mass = 2;
    o->owner->max_crew = o->owner->crew = sub_052c60(1);
}

int sub_052ca0(void)
{
    return 1000;
}
