/* The second ship of the second weapons module, drafts: sub_051f80 (0x51F80).
   sub_051f80 (rewrite round, 24.11: 87 -> 46 lines): the fragments are created with
   `vec_set_polar(&f->vel, f->facing, 0)` (length = facing, angle 0 - the old draft had the
   arguments swapped); `a = 0x100 - angle` (mov ah,0 / sub ah,al), no local for o->f43,
   `q2 = q * q`, the loop's `ang += 8` after melee_object_append, `ang + o->facing - 0x20`
   (permute.py). Left: dy in ebp and r in ecx in the original (here ebx/ebx), and the loop
   keeps 0x43 in ebp in the original. Tried: declaration orders (search.py, 1000), `ax *= ax`,
   int ax/ay/q, `for (...; i++, ang += 8)`, `*out` forms - no further gain. */
#include <stdlib.h>
#include "../mship.h"

extern char dat_0a9c00[], dat_0a9c0c[], dat_0a9c18[], dat_0a9c28[];
int sub_049660(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void melee_object_insert_before(struct mobj *o, struct mobj *next);
struct mobj *projectile_impact(struct mobj *o, struct mobj *by, struct hitpt at);
void melee_queue_ship_push(unsigned short side, int n);
void sub_0521d0(struct mobj *o);
void sub_052300(struct mobj *o);
void sub_052340(struct mobj *o);
void melee_queue_ship_remove(unsigned short side, int n);
void sub_051f80(struct mobj *o);
struct mobj *sub_0523e0(struct mobj *o, struct mobj *by, struct hitpt at);

#pragma pack(1)
struct player_input {               /* 5 bytes */
    void *button_state;
    unsigned char kind;             /* 1-3 human, 4 remote, 5-7 computer */
};
#pragma pack()

extern struct player_input player_input[2];
extern int dat_0c21f0, dat_0c21f4;
extern short dat_0c33ec[];
void sub_048c00(struct mobj *o, struct ai *a, int x);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);
void melee_object_free(struct mobj *o);

typedef void (*hitfn)(struct mobj *o, struct mobj *by, struct hitpt at);

void sub_051f80(struct mobj *o)
{
    struct mobj *t, *f;
    unsigned char a, ang;
    unsigned short i;
    int dx, dy, r;
    unsigned d, q, ax, ay, q2;

    a = o->facing;
    if (o->wait > 0) {
        o->wait--;
    } else {
        if (sub_049660(o, &a) > 0) {
            o->facing = a;
            o->flags |= 0x20;
        }
        o->wait = 2;
    }
    vec_set_polar(&o->vel, 0x500000, a);
    if (o->f43) {
        dx = coord_delta_wrap_x(((struct mobj *)o->f43)->pos.x - o->pos.x);
        dy = coord_delta_wrap_y(((struct mobj *)o->f43)->pos.y - o->pos.y);
        ax = abs(dx) >> 16;
        ay = abs(dy) >> 16;
        d = ax * ax + ay * ay;
        a = 0x100 - vec_angle_from_xy(dy, dx);
        r = fixmul(((struct mobj *)o->f43)->vel.x, fcos(a)) - fixmul(((struct mobj *)o->f43)->vel.y, fsin(a));
        q = abs(r) >> 16;
        q *= 15;
        q2 = q * q;
        if (r < 0)
            d -= q2;
        else
            d += q2;
        if (d < 0x2BF200)
            o->life = 1;
    }
    if (o->life == 1) {
        i = 0;
        ang = i << 3;
        for (; i < 8; i++) {
            f = melee_object_new(dat_0a9c0c);
            f->hp = 1;
            f->mass = 1;
            f->life = 0xF;
            f->flags = o->flags & 3 | 0x8508;
            f->wait = 4;
            f->update = sub_0521d0;
            f->hit = (hitfn)projectile_impact;
            f->wait2 = 1;
            f->f47 = 7;
            f->facing = ang + o->facing - 0x20;
            f->owner = o->owner;
            f->f43 = o->f43;
            vec_set_polar(&f->vel, f->facing, 0);
            f->old.x = o->pos.x + f->vel.x;
            f->old.y = o->pos.y + f->vel.y;
            entity_set_sprite_set(f, 0x43);
            entity_set_class(f, 4);
            melee_object_append(f);
            ang += 8;
        }
        o->flags |= 0x10;
        o->life = 0;
        play_sfx(0xEA9, 1, 0);
    }
}
