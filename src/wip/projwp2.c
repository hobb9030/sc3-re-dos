/* Weapons and projectiles, drafts: sub_04a100 (0x4A100), sub_04a220 (0x4A220).
   sub_04a100 matches (near round, 24.11): the final key store is a 5-bit bit-field assignment
   (`keys.k = 0x10`: `mov dl,[m]; and dl,0E0h; mov dh,dl; or dh,10h`), not `keys & 0xE0 | 0x10`;
   then declarations one per line s, k, q, t, ok (search.py --decls --split). */
#include "../mship.h"



extern char dat_0a98e0[], dat_0a98e8[], dat_0a98d0[];
extern signed char dat_0c2dd7;                 /* the special reload of this ship */

int sub_049660(struct mobj *o, unsigned char *ang);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void entity_play_animation(struct mobj *o);
int coord_delta_wrap_x(int d);
void sub_048c00(struct mobj *o, struct ai *a, int n);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);
char entity_get_sprite_set_idx(struct mobj *o);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void entity_next_frame(struct mobj *o);
void entity_prev_frame(struct mobj *o);
void vec_zero(struct mvec *v);
char sub_050550(struct mobj *o);
char sub_050700(struct mobj *o);
int coord_delta_wrap_y(int d);

/* the byte of the frame's keys of a ship (+0x16) as bit-fields: the low 5 bits are the keys */
struct kbits { unsigned char k : 5, r : 3; };

void sub_04a220(struct mobj *o)
{
    struct mship *s;
    int x;
    unsigned short k;
    int y;

    s = o->owner;
    if (!(o->flags & 0x40)) {
        if (o->wait2 == 0) {
            vec_zero(&o->vel);
            s->flags &= 0x7F;
        }
        if ((SHIP_STATE(s) & 0x10) && s->special_wait == 0 && ship_add_energy(s, -3)) {
            vec_zero(&o->vel);
            s->flags &= 0x70;
            o->life = 5;
            o->flags |= 0x460;
            entity_set_sprite_set(o, s->sprites[2]);
            play_sfx(s->sfx[2], 1, 0);
            s->special_wait = dat_0c2dd7;
        }
        return;
    }
    if (entity_get_sprite_set_idx(o) != s->sprites[2])
        return;
    s->weapon_wait++;
    s->special_wait++;
    s->regen_wait++;
    o->wait++;
    o->wait2++;
    k = o->life;
    if (k == 1) {
        o->flags &= 0xFBB7;
        o->flags |= 8;
        entity_set_sprite_set(o, s->sprites[0]);
    } else {
        k--;
        if (k < 2) {
            entity_prev_frame(o);
            o->flags |= 0x20;
            return;
        }
        if (k > 2) {
            entity_next_frame(o);
            o->flags |= 0x20;
            return;
        }
        x = o->old.x;
        y = o->old.y;
        do {
            o->old.x = melee_rand(1) % 10000 << 16;
            o->old.y = melee_rand(1) % 10000 << 16;
        } while (sub_050550(o) || sub_050700(o));
        o->pos.x = o->old.x;
        o->old.x = x;
        o->pos.y = o->old.y;
        o->old.y = y;
    }
    o->flags |= 0x20;
}
