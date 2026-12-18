/* Star systems, SC3.EXE 0x28840-0x28AEE: the table of 132 systems (name, flags, position,
   planets), resetting a system, distances, saving. */
#include <math.h>

#pragma pack(1)
struct star_system {                /* 0x1A bytes */
    char *name;                     /* +0x00 */
    char pad4[4];
    unsigned short flags;           /* +0x08 */
    short x, y, z;                  /* +0x0A */
    short planets;                  /* +0x10 */
    short f12;                      /* +0x12 */
    short first_planet;             /* +0x14 */
    char pad16[4];
};

struct fleet_pos {
    short system;                   /* +0x00 */
};
#pragma pack()

extern struct star_system star_system_table[132];

void save_write_raw(void *p, unsigned n);
void load_read_raw(void *p, unsigned n);
void planet_reset_visit(short n);
void digsite_reset_planet(short planet);
struct fleet_pos *fleet_get(int n);
void fleet_destroy(int n);
int  fleet_count(void);
#pragma intrinsic(sqrt)

void system_set_flag(short n, unsigned short flag, char on);

struct star_system *system_get(short n)
{
    if (n >= 0 && n < 132u)
        return &star_system_table[n];
    return 0;
}

void system_mark_visited(short n)
{
    system_set_flag(n, 4, 1);
}

int system_get_planet_count(short n)
{
    struct star_system *s;

    s = system_get(n);
    if (s)
        return s->planets;
    return 0;
}

int system_get_first_planet(short n)
{
    int i;

    i = n;
    if (system_get(n))
        i = star_system_table[i].first_planet;
    else
        i = -1;
    return i;
}

char system_test_flag(short n, unsigned short flag)
{
    struct star_system *s;

    s = system_get(n);
    if (s && (s->flags & flag))
        return 1;
    return 0;
}

void system_set_flag(short n, unsigned short flag, char on)
{
    struct star_system *s;

    s = system_get(n);
    if (s) {
        if (on)
            s->flags |= flag;
        else
            s->flags &= ~flag;
    }
}

void system_reset_contents(short n)
{
    struct star_system *s;
    struct fleet_pos *f;
    short p, last;
    int i;

    s = system_get(n);
    if (s) {
        p = system_get_first_planet(n);
        last = p + system_get_planet_count(n);
        for (; p <= last; p++) {
            planet_reset_visit(p);
            digsite_reset_planet(p);
        }
        for (i = 0; i < fleet_count(); i++) {
            f = fleet_get(i);
            if (f && n == f->system)
                fleet_destroy(i);
        }
    }
    /* runs with s == 0 too, as in the original */
    s->planets = 0;
    s->f12 = 0;
    system_set_flag(n, 0x80, 1);
}

int system_distance(short a, short b)
{
    int dx, dy, dz;

    dx = star_system_table[a].x - star_system_table[b].x;
    dy = star_system_table[a].y - star_system_table[b].y;
    dz = star_system_table[a].z - star_system_table[b].z;
    return floor(sqrt(dx * dx + dy * dy + dz * dz));
}

void save_chunk_syst(void)
{
    unsigned i;

    for (i = 0; i < 132; i++) {
        save_write_raw(&star_system_table[i].flags, 2);
        save_write_raw(&star_system_table[i].planets, 2);
        save_write_raw(&star_system_table[i].f12, 2);
    }
}

void load_chunk_syst(void)
{
    unsigned i;

    for (i = 0; i < 132; i++) {
        load_read_raw(&star_system_table[i].flags, 2);
        load_read_raw(&star_system_table[i].planets, 2);
        load_read_raw(&star_system_table[i].f12, 2);
    }
}
