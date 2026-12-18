/* Battle objects, SC3.EXE 0x44DC0-0x44F4F: melee_collision_pass, melee_update_world. */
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
void sub_044bb0(struct mobj *o);
unsigned short melee_entity_collisions(struct mobj *p, struct mobj *self, unsigned short kind, unsigned short mask);

void melee_collision_pass(void)
{
    struct mobj *o, *n;

    for (o = melee_object_first(); o; o = n) {
        if (!(o->flags & 0x800)) {
            melee_entity_update(o);
            if (melee_abort)
                return;
        }
        n = o ? o->next : 0;
        if (!(o->flags & 0x50) && !(o->flags & 0x80))
            melee_entity_collisions(n, o, 1, 0x800);
    }
}

void melee_update_world(void)
{
    struct mobj *o, *p, *n;

    o = melee_object_first();
    while (o) {
        if (o->flags & 0x800) {
            if (!(o->flags & 0x80))
                o->flags &= ~0x200;
            else
                o->flags &= ~0x80;
        } else {
            p = o;
            do {
                if (!(p->flags & 0x800)) {
                    melee_entity_update(p);
                    if (melee_abort)
                        return;
                }
                n = p ? p->next : 0;
                if (!(p->flags & 0x50) && !(p->flags & 0x80))
                    melee_entity_collisions(melee_object_first(), p, 1, 0x1800);
                p = n;
            } while (p);
        }
        if (o->flags & 0x10) {
            n = o ? o->next : 0;
            melee_object_free(o);
        } else {
            sub_044bb0(o);
            n = o ? o->next : 0;
        }
        o = n;
    }
}
