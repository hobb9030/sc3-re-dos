/* Computer-controlled ships (see mshipai.c; struct ai is walked as an array of struct aitgt
   here), SC3.EXE 0x48C00-0x4965F: sub_048c00, sub_048d40, ship_ai_scan_targets - what the
   AI of a ship sees in a frame, from a copy of its object: the slots of struct aitgt (0 the
   nearest ship and whether to attack it, 1 the nearest crew pod or 0x4000 object of the own
   side while the enemy is far or it homes on this ship, 2 the nearest threat - a weapon of the
   other side coming this way, 3 a heavy object (mass > 100) on a collision course, 4 the
   nearest object without an owner); then the ship's AI routine at +0x43 of struct mship
   (sub_048c00 and the like) gets the copy and the first 4 slots (10 are on the stack, 5 are
   filled). "Attack" is dropped when (unsigned)melee_rand(0) / 327 <= 1 (about 2 in 100); a ship
   of side flag 0x2000 is stored as the threat twice (as in the original). */
#include <stdlib.h>
#include "mship.h"

#pragma pack(1)
struct player_input {               /* 5 bytes */
    void *button_state;
    unsigned char kind;             /* 1-3 human, 4 remote, 5-7 computer */
};

struct srect {
    short x0, y0, x1, y1;
};
#pragma pack()

/* the AI routine of a ship (sub_048c00 and its callers): struct mship +0x43 */
typedef void (*ai_func)(struct mobj *o, struct aitgt *a, int n);
#define SHIP_AI(s) (*(ai_func *)(s)->pad43)

extern struct player_input player_input[2];
extern int dat_0c21f0, dat_0c21f4;

void sub_048320(struct mobj *o, struct aitgt *t);
void sub_048610(struct mobj *o, struct aitgt *t);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);
void vec_get(struct mvec *v, int *x, int *y);
void melee_object_free(struct mobj *o);
int key_last_code(void);
void sub_048aa0(struct mobj *o, struct aitgt *t);
char ship_ai_weapon_would_hit(struct mobj *o, struct mobj *t, short range);
short *entity_get_sprite_rect(struct mobj *o, struct srect *r);
unsigned isqrt32(unsigned n);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);
void sub_049f30(struct mobj *o);

void sub_048c00(struct mobj *o, struct aitgt *a, int n)
{
    struct mship *s;
    char busy, done;
    short range;

    s = o->owner;
    if (!o->wait || !o->wait2)
        busy = 0;
    else
        busy = 1;
    done = 1;
    if (s->weapon_wait == 0) {
        s->keys &= ~8;
        if (!(s->side & 4))
            done = 0;
    }
    switch (player_input[(o->flags & 2) >> 1].kind) {
    case 7:
        range = 0;
        break;
    case 6:
        range = 0x50;
        break;
    default:
        range = 0xA0;
        break;
    }
    if (key_last_code() == 0x143) {
        n = 1;
        a[0].mode = 0;
    }
    for (n--; n >= 0; n--) {
        if (!a[n].obj)
            continue;
        if (!busy && (n != 2 || !a[n].mode || (a[n].obj->flags & 0x4000) || (unsigned short)s->f47 >= 0x2D)) {
            sub_048aa0(o, &a[n]);
            busy = 1;
        }
        if (!done && (n == 0 || n == 2 && a[n].mode != (unsigned char)1)) {
            done = ship_ai_weapon_would_hit(o, a[n].obj, range);
            if (done)
                s->keys |= 8;
        }
    }
}

void sub_048d40(struct mship *s)
{
    short n, d;

    n = s->f1d * s->f1e;
    d = (signed char)s->turn_reload + (signed char)s->thrust_reload;
    if (d > 0)
        n /= d;
    else
        n /= 2;
    s->f47 = n;
}

void ship_ai_scan_targets(struct mship *s)
{
    char full;
    char busy;
    struct mobj *p;
    int enemy;
    struct aitgt cur;
    int ax;
    int dx;
    int dy;
    unsigned short steps;
    struct aitgt ai[10];
    struct mobj *next;
    int ay;
    short n;
    struct mobj e;
    struct mship *t;
    short size;
    struct srect r;

    if (s->f47 == 0)
        sub_048d40(s);
    e = *s->ent;
    if (!s->crew || !entity_get_class(&e))
        return;
    if (player_input[(e.flags & 2) >> 1].kind == (unsigned char)5)
        s->special_wait++;
    for (n = 0; n <= 4; n++) {
        ai[n].mode = 3;
        ai[n].obj = 0;
        ai[n].dist = 0xFFFF;
    }
    n--;
    full = s->f1e == s->f1d && (unsigned short)s->f47 >= 0x2D;
    busy = 1;
    if (e.wait == 0) {
        busy = 0;
        s->keys &= ~3;
    }
    if (e.wait2 == 0) {
        busy = 0;
        s->keys &= ~4;
    }
    entity_get_sprite_rect(&e, &r);
    size = r.x1 - r.x0 + (r.y1 - r.y0);
    for (p = melee_object_first(); p; p = next) {
        next = p ? p->next : 0;
        cur.obj = p;
        if (p->flags & 0x50)
            continue;
        if ((p->flags & e.flags) & 0x80)
            continue;
        if (((p->flags & e.flags) & 0x100) && e.owner == p->owner)
            continue;
        if (!e.mass && !cur.obj->mass)
            continue;
        dx = coord_delta_wrap_x(cur.obj->pos.x - e.pos.x);
        dy = coord_delta_wrap_y(cur.obj->pos.y - e.pos.y);
        ax = (abs(dx) + 0x8000) >> 16;
        ay = (abs(dy) + 0x8000) >> 16;
        if (cur.obj->mass > 100) {
            /* a heavy object: avoid it when it is about to hit */
            if (full)
                steps = 0x10;
            else if ((unsigned short)s->f47 > 0x2D)
                steps = 0x20;
            else
                steps = 0x30;
            cur.dist = sub_0480a0(cur.obj, &e, steps, size);
            if (busy || !cur.dist)
                continue;
            if (cur.dist > 1 || sub_0480a0(cur.obj, &e, 1, (size + 0x23) * 4)
                    || sub_0480a0(cur.obj, &e, steps * 2, (size + 0x28) * 4) > 1) {
                cur.f4 = vec_angle_from_xy(-dy, -dx);
                cur.mode = (full == 0) + 1;
                ai[3] = cur;
            } else if (!full) {
                e.wait2++;
                if (e.wait)
                    busy = 1;
            }
        } else if (cur.obj->flags & 4) {
            /* a ship: attack it (mode 2) or not (mode 0) */
            t = cur.obj->owner;
            if (t->f47 == 0)
                sub_048d40(t);
            cur.dist = isqrt32(ax * ax + ay * ay) >> 6;
            if (cur.dist > ai[0].dist)
                continue;
            if (!cur.dist)
                cur.dist = 1;
            ai[0].obj = cur.obj;
            ai[0].f4 = cur.obj->facing;
            ai[0].dist = cur.dist;
            if (busy || cur.obj->mass > 10
                    || (unsigned short)s->f49 < 4000
                       && ((unsigned short)s->f49 <= 200
                           || (unsigned short)t->f49 >= 4000 && (t->side & 4)
                           || s->f1d < t->f1d && (unsigned short)s->f49 < (unsigned short)t->f49))
                ai[0].mode = 0;
            else
                ai[0].mode = 2;
            if ((unsigned)melee_rand(0) / 0x147 <= 1)
                ai[0].mode = 0;
            if ((t->side & 0x20) && ship_ai_weapon_would_hit(cur.obj, &e, 0)) {
                cur.dist = 1;
                cur.mode = 1;
                cur.f4 = ai[0].f4;
                ai[2] = cur;
            }
            if (t->side & 0x2000) {
                cur.mode = 1;
                ai[2] = cur;
            }
        } else if (!cur.obj->owner) {
            /* an object without an owner */
            if (cur.obj->flags & 0x400)
                continue;
            cur.dist = isqrt32(ax * ax + ay * ay) >> 6;
            if (cur.dist >= ai[4].dist)
                continue;
            cur.f4 = cur.obj->vel.angle;
            cur.mode = 0;
            ai[4] = cur;
        } else {
            enemy = (cur.obj->flags & 3) != (e.flags & 3);
            if (enemy && cur.obj->update != sub_049f30 && ai[2].dist > 1 && cur.obj->life > 0) {
                /* a weapon of the other side */
                if (cur.obj->flags & 0x8000) {
                    if (!(cur.obj->flags & 0x4400) && s->f1d > 0x20
                            || (unsigned char)(cur.obj->vel.angle - vec_angle_from_xy(-dy, -dx) + 0x40) > (unsigned char)0x80) {
                        cur.dist = 0;
                    } else {
                        cur.dist = isqrt32(ax * ax + ay * ay) >> 6;
                        cur.mode = 2;
                        if (full) {
                            if (!cur.dist)
                                cur.dist = 1;
                            else if (cur.dist > 0x10)
                                cur.dist = 0;
                        } else {
                            if (!cur.dist)
                                cur.dist = 1;
                            else if (cur.dist > 0x10 || (unsigned short)s->f47 >= 0x2D && cur.dist > 8)
                                cur.dist = 0;
                        }
                    }
                } else if (player_input[(e.flags & 2) >> 1].kind != (unsigned char)7) {
                    cur.dist = 0;
                } else {
                    cur.dist = sub_0480a0(cur.obj, &e, (unsigned char)cur.obj->life, 0xA0);
                    cur.mode = 1;
                }
                if (cur.dist > 0 && (cur.dist < ai[2].dist || cur.dist == ai[2].dist && cur.mode == (unsigned char)1)) {
                    cur.f4 = cur.obj->vel.angle;
                    ai[2] = cur;
                }
            } else if (cur.obj->flags & 0x4000) {
                /* a crew pod, or an object of the own side */
                if (!(cur.obj->flags & 0x100) && (cur.obj->flags & 3) == (e.flags & 3) || cur.obj->update == sub_049f30) {
                    if (ai[1].dist > 1) {
                        cur.dist = isqrt32(ax * ax + ay * ay) >> 6;
                        if (!cur.dist)
                            cur.dist = 1;
                        if (ai[1].dist > cur.dist
                                && (ai[0].dist > 0x20 || ai[0].dist > 8 && s->ent == cur.obj->f43)) {
                            cur.mode = 0;
                            cur.f4 = 0;
                            ai[1] = cur;
                        }
                    }
                }
            }
        }
    }
    SHIP_AI(s)(&e, ai, n);
}
