/* Races, SC3.EXE 0x28700-0x2883F (see race.c): strength of a side, dialog node, saving. */

#pragma pack(1)
struct race {                       /* 0x15 bytes */
    unsigned short flags;           /* +0x00 */
    char cls;                       /* +0x02: side */
    short node;                     /* +0x03: dialog node */
    unsigned char env[4];           /* +0x05 */
    int temp_min, temp_max;         /* +0x09 */
    char pad[4];
};

struct race_save {                  /* the saved part, 5 bytes */
    unsigned short flags;
    char cls;
    short node;
};

struct planet_env {
    char pad[0x18];
    unsigned char env[4];           /* +0x18 */
};

struct fleet_side {
    char pad[0x22];
    signed char side;               /* +0x22 */
};

struct colony_race {
    char pad[8];
    signed char race;               /* +0x08 */
    char pad9[7];
    short pop;                      /* +0x10 */
};
#pragma pack()

extern struct race race_table[29];

void ui_post_event(int type, int arg);
int  fleet_count(void);
struct fleet_side *fleet_get(int n);
int  fleet_split_race(int n, signed char race);
signed char fleet_get_ship_race(int n);
void fleet_set_side(int n, signed char side);
int  fleet_strength(int n);
signed char colony_get_race(int colony);
void colony_reset_priority(int colony, int priority);
struct colony_race *colony_find(short n);
struct planet_env *planet_get(short n);
void save_write_raw(void *p, unsigned n);
void load_read_raw(void *p, unsigned n);

struct race *race_get(signed char r);

int race_strength(signed char r)
{
    struct fleet_side *f;
    struct colony_race *c;
    int i, sum;

    sum = 0;
    for (i = 0; i < fleet_count(); i++) {
        f = fleet_get(i);
        if (f && r == f->side)
            sum += fleet_strength(i);
    }
    for (i = 0; i < 0x404; i++) {
        c = colony_find(i);
        if (c && r == c->race)
            sum += c->pop;
    }
    return sum;
}

void race_set_dialog_node(signed char r, short node)
{
    struct race *p;

    p = race_get(r);
    if (p)
        p->node = node;
}

int race_get_dialog_node(signed char r)
{
    struct race *p;

    p = race_get(r);
    if (p)
        return p->node;
    return -1;
}

void save_chunk_race(void)
{
    struct race_save s;
    int i;

    for (i = 0; i < 29; i++) {
        s.flags = race_table[i].flags;
        s.cls = race_table[i].cls;
        s.node = race_table[i].node;
        save_write_raw(&s, 5);
    }
}

void load_chunk_race(void)
{
    struct race_save s;
    int i;

    for (i = 0; i < 29; i++) {
        load_read_raw(&s, 5);
        race_table[i].flags = s.flags;
        race_table[i].cls = s.cls;
        race_table[i].node = s.node;
    }
}
