/* Battle objects, SC3.EXE 0x44BE0-0x44DBF: the collisions of every pair of objects (found by permute.py). */

#pragma pack(1)
struct pos {
    int x, y;
};

struct hitpt {
    int x, y;
};

struct mobj {
    char pad0[8];
    struct mobj *next;                                      /* +0x08 */
    void (*update)(struct mobj *o);                         /* +0x0C */
    void (*commit)(struct mobj *o);                         /* +0x10 */
    void (*hit)(struct mobj *o, struct mobj *by, struct hitpt at); /* +0x14 */
    void (*on_death)(struct mobj *o);                       /* +0x18 */
    unsigned short flags;                                   /* +0x1C */
    char pad1e[2];
    unsigned short life;                                    /* +0x20 */
    char solid;                                             /* +0x22 */
    char pad23[4];
    int vx, vy;                                             /* +0x27 */
    struct pos old;                                         /* +0x2F */
    struct pos pos;                                         /* +0x37 */
    void *owner;                                            /* +0x3F */
};
#pragma pack()

extern char melee_abort;

void melee_object_clear_owner(struct mobj *o);
int coord_wrap_x(int x);
int coord_wrap_y(int y);
struct mobj *melee_object_first(void);
void melee_object_free(struct mobj *o);
unsigned short melee_check_collision(struct mobj *a, struct mobj *b, int kind, struct hitpt *at);
void melee_collision_response(struct mobj *a, struct mobj *b);
void melee_entity_update(struct mobj *o);

unsigned short melee_entity_collisions(struct mobj *p, struct mobj *self, unsigned short kind, unsigned short mask)
{
    struct hitpt at;
    struct mobj *o;
    unsigned short sf, of;
    unsigned f;

    for (;;) {
        o = p;
        if (!p)
            break;
        if (!(p->flags & mask)) {
            melee_entity_update(p);
            if (melee_abort)
                return 0;
        }
        p = p ? p->next : 0;
        if (o == self)
            continue;
        if (o->flags & 0x50u)
            continue;
        f = o->flags & self->flags;
        if (f & 0x80)
            continue;
        if ((f & 0x100) && self->owner == o->owner)
            continue;
        if (self->solid == 0 && o->solid == 0)
            continue;
        sf = self->flags;
        of = o->flags;
        if ((sf | of) & 0x400) {
            if ((sf & 8) && self->life > 1)
                continue;
            if ((of & 8) && o->life > 1)
                continue;
        }
        if (melee_check_collision(self, o, kind, &at) != 1)
            continue;
        of = o->flags;
        sf = self->flags;
        if (of & 4) {
            o->hit(o, self, at);
            self->hit(self, o, at);
        } else {
            self->hit(self, o, at);
            o->hit(o, self, at);
        }
        if (self->flags & 0x80) {
            if (!(sf & 0x80) && !(sf & 0x400) && !(of & 0x400))
                melee_collision_response(self, o);
        } else if (self->flags & 0x50) {
            self->flags |= 0x80;
        }
    }
    return self->flags & 0x80;
}
