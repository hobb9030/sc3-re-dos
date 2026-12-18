/* Computer-controlled ships, SC3.EXE 0x480A0-0x4860F: sub_0480a0, sub_048230, sub_048290,
   sub_048320. */
#include <stdlib.h>
#include "mship.h"

void vec_get(struct mvec *v, int *x, int *y);
unsigned short melee_check_collision(struct mobj *a, struct mobj *b, int kind, struct hitpt *at);
int coord_wrap_x(int x);
int coord_wrap_y(int y);

void sub_049f30(struct mobj *o);
void vec_get_scaled(struct mvec *v, int *x, int *y, short n);
int coord_delta_wrap_x(int d);
int coord_delta_wrap_y(int d);
int vec_angle_from_xy(int y, int x);

short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r)
{
    struct mobj b;
    int by;
    int i;
    int ay;
    struct hitpt at;
    int ax;
    int bx;
    struct mobj a;

    if ((o->flags & 0x400) && o->life < n)
        n = o->life;
    if ((t->flags & 0x400) && t->life < n)
        n = t->life;
    vec_get(&o->vel, &ax, &ay);
    vec_get(&t->vel, &bx, &by);
    a = *o;
    b = *t;
    if (r) {
        a.f48 = r;
        b.f48 = r;
    } else {
        a.f48 = -1;
        b.f48 = -1;
    }
    for (i = 1; i <= n; i++) {
        if (melee_check_collision(&a, &b, 1, &at))
            return i;
        a.old.x = coord_wrap_x(a.old.x + ax);
        a.old.y = coord_wrap_y(a.old.y + ay);
        b.old.x = coord_wrap_x(b.old.x + bx);
        b.old.y = coord_wrap_y(b.old.y + by);
    }
    return 0;
}

char sub_048230(struct mobj *o, unsigned char ang)
{
    struct mship *s;

    s = o->owner;
    ang -= o->facing;
    if ((unsigned char)(ang + 8) > 0x10) {
        if (ang == (unsigned char)0x80) {
            ang = ang + (melee_rand(0) & 1) ? 0x10 : -0x10;
        }
        if (ang < (unsigned char)0x80) {
            s->keys |= 2;
            o->facing++;
        } else {
            s->keys |= 1;
            o->facing--;
        }
        return 1;
    }
    return 0;
}

char sub_048290(struct mobj *o, unsigned char ang)
{
    struct mship *s;
    char go;

    s = o->owner;
    if (s->keys & 4)
        go = 1;
    else
        go = ((unsigned char)(ang - o->vel.angle) || !(SHIP_STATE(s) & 0xC0) || (SHIP_STATE(s) & 0x100))
             && ((ang = ang - o->facing + 0x40) >= 0x38 && ang <= 0x48
                 || (SHIP_STATE(s) & 0x40) && ang <= (unsigned char)0x80);
    if (go) {
        ship_apply_thrust(o);
        s->keys |= 4;
    }
    return go;
}

void sub_048320(struct mobj *o, struct aitgt *t)
{
    unsigned short side;
    struct mobj *e;
    int ox;
    int oy;
    unsigned short bit;
    unsigned char away;
    int dx;
    int ex;
    unsigned char ang;
    struct mship *es;
    struct mvec ov;
    short mode;
    unsigned char d;
    struct mship *s;
    int dy;
    struct mvec ev;
    int ey;

    ov = o->vel;
    vec_get_scaled(&ov, &ox, &oy, t->dist);
    o->pos.x = o->old.x + ox;
    o->pos.y = o->old.y + oy;
    e = t->obj;
    ev = e->vel;
    vec_get_scaled(&ev, &ex, &ey, t->dist);
    dx = e->old.x + ex - o->pos.x;
    dy = e->old.y + ey - o->pos.y;
    dx = coord_delta_wrap_x(dx);
    dy = coord_delta_wrap_y(dy);
    ang = vec_angle_from_xy(dy, dx);
    mode = 0;
    if (o->wait == 0)
        mode = 3;
    if (o->wait2 == 0) {
        if ((e->flags & 4) || (e->flags & 3) == (o->flags & 3) || e->update == sub_049f30)
            mode |= 4;
    }
    away = ang + 0x80;
    if ((e->flags & 4) && e->mass <= 10) {
        s = o->owner;
        es = e->owner;
        if ((unsigned short)s->f47 < 150 || (unsigned short)s->f49 <= 200) {
            if (t->dist < 24)
                goto done;
            if (s->f1d * 2 / 3 >= es->f1d && !(SHIP_STATE(es) & 0x40))
                goto done;
        }
        side = es->side;
        if ((unsigned short)s->f47 >= 45) {
            d = t->f4;
            for (bit = 0x80; bit <= 0x400; bit <<= 1, d += 0x40) {
                if ((side & bit) && (unsigned char)(away - d + 0x20) <= (unsigned char)0x40 && (ex || ey)
                        && (unsigned char)(ev.angle + 0x80 - d + 0x30) <= 0x60) {
                    ang = away;
                    break;
                }
            }
        }
        if (ang != away && (ex || ey) && t->dist >= 24 && (unsigned char)(ang - ev.angle + 0x20) <= (unsigned char)0x40) {
            if ((unsigned char)(ev.angle - ov.angle + 0x20) <= (unsigned char)0x40
                    && ((SHIP_STATE(s) & 0x80) && !(SHIP_STATE(s) & 0x40) || (side & 0x1000)))
                ang = away;
            else if ((unsigned char)(away - o->facing + 0x20) <= (unsigned char)0x40)
                ang = away;
        }
    }
done:
    if (mode & 3)
        sub_048230(o, ang);
    if (mode & 4)
        sub_048290(o, ang);
}
