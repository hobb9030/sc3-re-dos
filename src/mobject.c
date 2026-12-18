/* Battle objects and vectors, SC3.EXE 0x413B0-0x4175F: melee_object_pool_init,
   melee_object_new, melee_object_append, melee_object_insert_before, melee_object_first,
   melee_object_last, melee_object_free, melee_object_clear_owner, vec_get, vec_get_scaled,
   vec_zero, vec_set_polar, vec_set_xy, vec_add, coord_wrap_x, coord_wrap_y, coord_delta_wrap_x,
   coord_delta_wrap_y. */
#include <string.h>
#include "mship.h"

extern struct mobj dat_0e9050[768];     /* the pool */
extern struct mobj *dat_0f8350;         /* free objects */
extern struct mobj *dat_0f8354;         /* the first live object */
extern struct mobj *dat_0f8358;         /* the last live object */
extern short dat_0c221c;                /* the number of free objects */

void vec_zero(struct mvec *v);
void vec_set_xy(struct mvec *v, int x, int y);
int vec_angle_from_xy(int y, int x);
void entity_set_color(struct mobj *o, unsigned char c);

void melee_object_pool_init(void)
{
    int i;

    for (i = 0; i < 768; i++) {
        dat_0e9050[i].next = &dat_0e9050[i + 1];
        dat_0e9050[i].prev = 0;
    }
    dat_0e9050[767].next = 0;
    dat_0f8350 = dat_0e9050;
    dat_0f8354 = 0;
    dat_0f8358 = 0;
}

struct mobj *melee_object_new(char *name)
{
    struct mobj *o;

    dat_0c221c--;
    o = dat_0f8350;
    dat_0f8350 = o->next;
    memset(o, 0, sizeof(struct mobj));
    o->wait = 1;
    o->f24 = 0x10;
    o->wait2 = 1;
    o->name = name;
    vec_set_xy(&o->vel, 0, 0);
    o->f47 = 0;
    o->f48 = 0;
    entity_set_color(o, 0xF);
    entity_set_class(o, 0);
    o->f4c = 0;
    o->frame = 0;
    return o;
}

void melee_object_append(struct mobj *o)
{
    o->prev = dat_0f8358;
    o->next = 0;
    if (!dat_0f8354)
        dat_0f8354 = o;
    if (dat_0f8358)
        dat_0f8358->next = o;
    dat_0f8358 = o;
}

void melee_object_insert_before(struct mobj *o, struct mobj *next)
{
    if (!next || !dat_0f8354) {
        melee_object_append(o);
        return;
    }
    if (next == dat_0f8354)
        dat_0f8354 = o;
    if (next->prev)
        next->prev->next = o;
    o->prev = next->prev;
    o->next = next;
    next->prev = o;
}

struct mobj *melee_object_first(void)
{
    return dat_0f8354;
}

struct mobj *melee_object_last(void)
{
    return dat_0f8358;
}

void melee_object_free(struct mobj *o)
{
    dat_0c221c++;
    if (o == dat_0f8354)
        dat_0f8354 = dat_0f8354->next;
    if (o == dat_0f8358)
        dat_0f8358 = dat_0f8358->prev;
    if (o->prev)
        o->prev->next = o->next;
    if (o->next)
        o->next->prev = o->prev;
    o->prev = 0;
    o->next = dat_0f8350;
    dat_0f8350 = o;
}

void melee_object_clear_owner(void *t)
{
    struct mobj *e;

    for (e = melee_object_first(); e; e = e ? e->next : 0) {
        if (e->f43 == t)
            e->f43 = 0;
    }
}

void vec_get(struct mvec *v, int *x, int *y)
{
    *x = v->x;
    *y = v->y;
}

void vec_get_scaled(struct mvec *v, int *x, int *y, short n)
{
    *x = v->x * n;
    *y = v->y * n;
}

void vec_zero(struct mvec *v)
{
    v->angle = 0;
    v->x = 0;
    v->y = 0;
}

void vec_set_polar(struct mvec *v, int len, unsigned char a)
{
    v->angle = a;
    v->x = fixmul(len, fcos(a));
    v->y = fixmul(len, fsin(a));
}

void vec_set_xy(struct mvec *v, int x, int y)
{
    if (x || y) {
        v->angle = vec_angle_from_xy(y, x);
        v->x = x;
        v->y = y;
    } else {
        vec_zero(v);
    }
}

void vec_add(struct mvec *v, int x, int y)
{
    x += v->x;
    y += v->y;
    vec_set_xy(v, x, y);
}

int coord_wrap_x(int x)
{
    if (x < 0)
        return x + 0x27100000;
    if (x >= 0x27100000)
        return x - 0x27100000;
    return x;
}

int coord_wrap_y(int y)
{
    if (y < 0)
        return y + 0x27100000;
    if (y >= 0x27100000)
        return y - 0x27100000;
    return y;
}

int coord_delta_wrap_x(int d)
{
    if (d < 0) {
        if (-d >= 0x13880000)
            return d + 0x27100000;
    } else if (d >= 0x13880000) {
        return d - 0x27100000;
    }
    return d;
}

int coord_delta_wrap_y(int d)
{
    if (d < 0) {
        if (-d >= 0x13880000)
            return d + 0x27100000;
    } else if (d >= 0x13880000) {
        return d - 0x27100000;
    }
    return d;
}
