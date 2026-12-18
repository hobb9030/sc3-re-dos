/* The fourth ship of the second weapons module, drafts: sub_053020 (0x53020). */
#include "../mship.h"

extern char dat_0a9c88[];
int sub_0497f0(struct mobj *o, unsigned char *ang);
void vec_set_polar(struct mvec *v, int len, unsigned char a);
int vec_angle_from_xy(int y, int x);
void entity_set_sprite_set(struct mobj *o, unsigned char set);
void ship_on_hit(struct mobj *o, struct mobj *by, struct hitpt at);
void sub_048c00(struct mobj *o, struct ai *a, int x);
short sub_0480a0(struct mobj *o, struct mobj *t, unsigned char n, short r);
void sub_052d50(struct mobj *o);
void sub_053020(struct mobj *o, struct mobj *by, struct hitpt at);

void sub_053020(struct mobj *o, struct mobj *by, struct hitpt at)
{
    unsigned char a;
    int vx, vy, nx, ny;

    if (o->life > 1 && (by->flags & 0x400) && by->mass && o->owner) {
        if (o->owner->energy >= by->mass) {
            a = vec_angle_from_xy(at.y - o->pos.y, at.x - o->pos.x) - by->vel.angle;
            if (a > (unsigned char)0x40 && a < 0xC0) {
                o->life += by->mass;
                by->facing += 0x80;
                by->vel.angle += 0x80;
                vx = by->vel.x;
                vy = by->vel.y;
                nx = fixmul(vx, fcos(0x80)) - fixmul(vy, fsin(0x80));
                by->vel.x = nx;
                ny = fixmul(nx, fsin(0x80)) + fixmul(vy, fcos(0x80));
                by->f43 = 0;
                by->pos.y += ny;
                by->vel.y = ny;
                by->flags &= ~0x100;
                by->pos.x += nx;
                by->flags ^= 3;
            }
            by->flags |= 0x80;
            return;
        }
        o->life = 1;
        entity_set_sprite_set(o, 0x47);
        by->mass -= o->owner->energy;
        o->owner->energy = 0;
        ship_on_hit(o, by, at);
        return;
    }
    ship_on_hit(o, by, at);
}
