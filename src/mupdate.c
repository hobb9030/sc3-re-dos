/* Battle objects, SC3.EXE 0x44AC0-0x44BDF: melee_entity_update, sub_044bb0. */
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

void melee_entity_update(struct mobj *o)
{
    unsigned short f;
    int vx, vy;

    if (o->life == 0) {
        if (o->owner)
            melee_object_clear_owner(o);
        o->flags |= 0x10;
        if (o->on_death)
            o->on_death(o);
        if (melee_abort)
            return;
    }
    f = o->flags;
    if (!(f & 0x10)) {
        if (f & 8) {
            o->pos = o->old;
            if (f & 4)
                f &= ~8;
        }
        if (o->update && !(f & 8)) {
            o->update(o);
            f = o->flags;
        }
        if (!(f & 0x2000)) {
            vx = o->vx;
            vy = o->vy;
            if (vx || vy) {
                o->flags |= 0x20;
                o->pos.x = coord_wrap_x(o->pos.x + vx);
                o->pos.y = coord_wrap_y(o->pos.y + vy);
            }
        }
        if (f & 0x400)
            o->life--;
    }
    o->flags = f & 0xEF7F | 0x800;
}

void sub_044bb0(struct mobj *o)
{
    if (o->commit)
        o->commit(o);
    o->old = o->pos;
    o->flags = o->flags & 0xF7D7 | 0x1000;
}
