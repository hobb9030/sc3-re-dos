/* The first ship of the second weapons module, drafts: sub_051000 (0x51000), sub_051660
   (0x51660).
   sub_051000: restoring f1e before SHIP_STATE (`s->f1e = c1e; SHIP_STATE(s) = st; s->f1d = c1d;`)
   gives the original registers (dl/cx/dh), 6 -> 2 lines; left: the original stores SHIP_STATE
   first. Tried every order of the saves, the sets and the restores, declaration orders, types
   of c1e/st/c1d, reusing ang/b/face/n for them - 2 lines at best.
   sub_051660 (rewrite round, 24.11: 163 -> 2 real lines): `entity_get_class(l) == (char)4`
   (a char compare; with int the whole function shifted registers), `if (!s->ent) return;
   e = s->ent;`, the flags of both new objects stored before life/hp, `g->facing = a + 0x80`
   before update/hit. Left: the original reloads t from its slot for melee_object_insert_before
   after loading o->next into edx; wcc386 here copies t (still in edx) to eax first. Tried: the
   commit/owner stores swapped, o->next in a local, a second variable for t, the callee
   without a prototype, search.py over declarations (1500) - no gain. (try.py --exact shows 5
   lines: the other 3 are the alignment filler after the original, absent at the end of this
   file.)
   Near round (24.11): sub_051000: search.py over the declarations together with the orders of
   the three saves and the three restores (1500 random) - best 2, no gain. */
#include <stdlib.h>
#include "../mship.h"

extern char dat_0a9bb4[], dat_0a9bc4[], dat_0a9bd0[], dat_0a9be4[];

int sub_049660(struct mobj *o, unsigned char *ang);
int vec_angle_from_xy(int y, int x);
void sub_048c00(struct mobj *o, struct ai *a, int x);
signed char sub_050b70(struct mobj *o, char flag);
void melee_queue_ship_remove(unsigned short side, int n);
void sub_051000(struct mobj *o);
void sub_050df0(struct mobj *o);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
unsigned isqrt32(unsigned n);
unsigned short ship_apply_thrust(struct mobj *o);
void entity_next_frame(struct mobj *o);
void entity_set_color(struct mobj *o, unsigned char c);
void melee_draw_world_line(int x1, int y1, int x2, int y2, int color);
void melee_object_insert_before(struct mobj *o, struct mobj *next);
void vec_get_scaled(struct mvec *v, int *x, int *y, short n);
void melee_queue_ship_push(unsigned short side, int n);
void sub_050e30(struct mobj *o);
void sub_051630(struct mobj *o);
void sub_051490(struct mobj *o, struct mobj *by, struct hitpt at);
struct mobj *melee_object_last(void);
void entity_set_sprite_set(struct mobj *o, unsigned char set);

void sub_051000(struct mobj *o)
{
    struct mobj *e, *next, *best, *t, *g;
    struct mship *s;
    struct mvec v;
    unsigned char ang, face, b;
    int dx, dy, ax, ay;
    unsigned short r;
    short d;
    int n;
    unsigned char c1e;
    unsigned short st;
    unsigned char c1d;

    if (o->owner->crew == 0 && o->owner->ent->life == 1 && (o->owner->ent->flags & 0x440) == 0x440) {
        o->life = 0;
        o->wait = 1;
        o->flags |= 0x50;
    }
    if (o->wait & 0xF) {
        o->wait--;
        return;
    }
    o->wait2 &= ~4;
    best = 0;
    for (e = melee_object_first(); e; e = next) {
        next = e ? e->next : 0;
        if (e->mass > 100) {
            dx = e->old.x - o->old.x;
            dx = coord_delta_wrap_x(dx);
            dy = e->old.y - o->old.y;
            dy = coord_delta_wrap_y(dy);
            ax = (abs(dx) + 0x8000) >> 16;
            ax *= ax;
            ay = (abs(dy) + 0x8000) >> 16;
            ay *= ay;
            ax += ay;
            if ((unsigned)ax <= 160000) {
                ang = vec_angle_from_xy(dy, dx);
                d = (unsigned char)(ang - o->vel.angle + 0x20);
                if (d <= (short)0x40) {
                    best = e;
                    next = 0;
                }
                o->wait2 |= 4;
            }
        } else if ((e->flags & 4) && e->owner->crew) {
            if ((3 & e->flags) != (o->flags & 3)) {
                if (o->flags & 0x100)
                    best = e;
            } else if (!best) {
                best = e;
            }
        }
    }
    face = o->facing;
    if (!best) {
        d = -1;
    } else {
        melee_draw_world_line(best->old.x, best->old.y, o->old.x, o->old.y, 0xF);
        dx = best->old.x - o->old.x;
        dx = coord_delta_wrap_x(dx);
        dy = best->old.y - o->old.y;
        dy = coord_delta_wrap_y(dy);
        ax = (abs(dx) + 0x8000) >> 16;
        ay = (abs(dy) + 0x8000) >> 16;
        t = best;
        if (best->mass > 100) {
            d = (unsigned char)(ang - face + 0x20);
            if (d > (short)0x40)
                d = 0;
            else if (d < (short)0x20)
                face += 0x10;
            else
                face -= 0x10;
        } else {
            if ((best->flags & 3) == (o->flags & 3) && (o->flags & 0x100)) {
                entity_next_frame(o);
                o->flags &= 0xFEDF;
                o->flags |= 0x20;
            }
            n = (short)(isqrt32(ax * ax + ay * ay) >> 6);
            if (!n)
                n = 1;
            v = t->vel;
            vec_get_scaled(&v, &dx, &dy, n);
            dx = coord_delta_wrap_x(t->old.x + dx - o->old.x);
            dy = coord_delta_wrap_y(t->old.y + dy - o->old.y);
            d = (unsigned char)(vec_angle_from_xy(dy, dx) - face);
            if (d > 0) {
                if ((short)0x80 > d)
                    face += 0x10;
                else
                    face -= 0x10;
            }
        }
    }
    o->facing = face;
    if (d < 0x10 || d > 0xF0 || (o->wait2 & 1) && !(o->wait2 & 4)) {
        s = o->owner;
        c1e = s->f1e;
        st = SHIP_STATE(s);
        c1d = s->f1d;
        SHIP_STATE(s) = o->wait2 << 6;
        s->f1e = 8;
        s->f1d = 0x20;
        r = ship_apply_thrust(o);
        s->f1e = c1e;
        SHIP_STATE(s) = st;
        s->f1d = c1d;
        if ((o->wait2 & 4) || d != 0 || !(r & 0xC0)) {
            g = melee_object_new(dat_0a9bb4);
            melee_object_insert_before(g, melee_object_first());
            g->flags = 0x448;
            g->life = 1;
            g->wait2 = 1;
            entity_set_class(g, 1);
            b = face + 0x80;
            entity_set_color(g, 0x12);
            g->old = o->old;
            g->old.x += fixmul(0x80000, fcos(b));
            g->old.y += fixmul(0x80000, fsin(b));
            g->on_death = sub_050df0;
            g->owner = s;
            g->pos = g->old;
            g->life--;
            g->flags |= 0x800;
        }
        o->wait2 = r >> 6;
    }
}

void sub_051660(struct mobj *o)
{
    struct mship *s;
    struct mobj *e;
    struct mobj *t;
    struct mobj *g, *l;
    unsigned char a;
    int lim;

    if (o->life)
        return;
    entity_set_class(o, 0);
    s = o->owner;
    if (!s->ent)
        return;
    e = s->ent;
    t = melee_object_new(dat_0a9bc4);
    t->flags = o->flags & 3 | 0x1D60;
    t->life = 1;
    t->f4c = o->f4c;
    t->old = e->pos;
    t->wait = o->wait;
    t->wait2 = o->wait2;
    if (t->wait) {
        t->wait--;
    } else if ((SHIP_STATE(s) & 0x10) && (SHIP_STATE(s) & 3)) {
        if (SHIP_STATE(s) & 2)
            t->wait2 += 0x10;
        else
            t->wait2 -= 0x10;
        t->wait = 3;
        play_sfx(0xE9E, 1, 0);
    }
    a = e->facing + t->wait2;
    s->side &= ~0x780;
    s->side |= 0x80 << (unsigned char)(t->wait2 + 0x20) / 0x40;
    t->facing = a;
    if ((SHIP_STATE(s) & 8) && (l = melee_object_last()) != o && (l->flags & 3) == (o->flags & 3)
            && (l->flags & 8) && entity_get_class(l) == (char)4) {
        g = melee_object_new(dat_0a9bd0);
        t->old.x -= fixmul(0x80000, fcos(a));
        t->old.y -= fixmul(0x80000, fsin(a));
        g->flags = o->flags & 3 | 0x548;
        g->life = 4;
        g->old.x = t->old.x + fixmul(0x980000, fcos(a));
        g->old.y = t->old.y + fixmul(0x980000, fsin(a));
        entity_set_sprite_set(g, 0x40);
        g->update = sub_051630;
        g->owner = s;
        entity_set_class(g, 4);
        melee_object_append(g);
    }
    t->pos = t->old;
    entity_set_class(t, entity_get_class(e));
    entity_set_color(t, entity_get_color(e));
    t->commit = o->commit;
    t->owner = s;
    melee_object_insert_before(t, o->next);
    if (s->special_wait == 0 && (SHIP_STATE(s) & 0x10) && (SHIP_STATE(s) & 8) && s->crew > 1) {
        lim = o->owner->f1c ? 12 : 8;
        if (sub_050b70(o, 0) < lim && sub_049660(e, &a) >= 0) {
            g = melee_object_new(dat_0a9be4);
            g->flags = o->flags & 3 | 0x4108;
            g->life = 1;
            g->hp = 3;
            g->mass = 1;
            a = e->facing;
            g->old.x = e->old.x - fixmul(0x980000, fcos(a));
            g->old.y = e->old.y - fixmul(0x980000, fsin(a));
            entity_set_sprite_set(g, 0x3D);
            g->wait = 0;
            g->facing = a + 0x80;
            g->update = sub_051000;
            g->hit = sub_051490;
            g->owner = s;
            entity_set_class(g, 4);
            melee_object_append(g);
            ship_add_crew(s, -1);
            play_sfx(0xEA0, 1, 0);
            s->special_wait = s->special_reload;
        }
    }
}
