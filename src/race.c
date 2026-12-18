/* Races, SC3.EXE 0x283E0-0x2855F (and racedlg.c, wip/racewip.c): the table of 29 races (flags, class = side, dialog node,
   preferred environment and temperatures), suitability of a planet, saving. */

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
int  abs(int x);
#pragma intrinsic(abs)

struct race *race_get(signed char r)
{
    if (r >= 0 && r < (signed char)29)
        return &race_table[r];
    return 0;
}

int race_count(void)
{
    return 29;
}

char race_get_class(signed char r)
{
    struct race *p;

    p = race_get(r);
    if (p)
        return p->cls;
    return 1;
}

void race_set_class(signed char r, signed char cls)
{
    short c;
    int i, n;
    struct fleet_side *f;

    race_table[r].cls = cls;
    ui_post_event(0x4000, 0x13);
    for (i = 0; i < fleet_count(); i++) {
        f = fleet_get(i);
        if (f && f->side != cls) {
            n = fleet_split_race(i, r);
            if (fleet_get_ship_race(n) == r)
                fleet_set_side(n, cls);
        }
    }
    for (c = 0; c < 0x404; c++)
        if (colony_get_race(c) == r)
            colony_reset_priority(c, cls);
}

char race_test_flag(signed char r, unsigned short flag)
{
    if (race_get(r) && (race_table[r].flags & flag))
        return 1;
    return 0;
}

void race_set_flag(signed char r, unsigned short flag, char on)
{
    struct race *p;

    p = race_get(r);
    if (p) {
        if (on)
            p->flags |= flag;
        else
            p->flags &= ~flag;
    }
}
