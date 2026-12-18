/* Drafts of the race module (SC3.EXE 0x283E0-0x2883F, see race.c):
   race_planet_suitability (0x28560): the order of the four distances and the max.
     Rewrite round (24.11): 100 -> 88 lines with --exact (most of the rest is the jump table of
     race_get_kind after it; the body 42 -> 29): rc copied to rc2 (the original keeps race_get's
     result in ebx and edi; env read through rc2, the temperatures through rc) and the first two
     maxima as `?:` put d0 in ebp, d1/d2 in [esp+4]/[esp+8] as the original. Left: the original
     sets worst (ebx) = d0 before the compares and keeps it there; ours builds max(d0,d1) in eax.
     Tried: all 720 orders of the int locals (no effect), if-forms of the max (d0 in a slot),
     max() macro forms (worse), the third maximum as ?: (worse); permute.py only offered
     `(char)256` (wrong). 
   race_get_kind (0x286E0): matches, but its jump table follows the end of
   race_planet_suitability, so it can only leave wip with it. */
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

struct race *race_get(signed char r);

int race_planet_suitability(signed char r, short planet, int temp)
{
    struct race *rc, *rc2; struct planet_env *p;
    int d0, d1, d2, d3, worst, t;

    rc = race_get(r);
    rc2 = rc;
    p = planet_get(planet);
    if (rc && p) {
        d0 = abs(p->env[0] - rc2->env[0]);
        d1 = abs(p->env[1] - rc2->env[1]);
        d2 = abs(p->env[2] - rc2->env[2]);
        d3 = abs(p->env[3] - rc2->env[3]);
        worst = d0 < d1 ? d1 : d0;
        worst = worst < d2 ? d2 : worst;
        if (worst < d3)
            worst = d3;
        if (temp < rc->temp_min)
            t = rc->temp_min - temp;
        else if (temp > rc->temp_max)
            t = temp - rc->temp_max;
        else
            t = 0;
        t *= 6;
        if (t > 256)
            t = 256;
        if (worst > t)
            t = worst;
        return (256 - t) * 100 / 256;
    }
    return 0;
}

char race_get_kind(unsigned char r)
{
    switch (r) {
    case 1: case 7: case 12: case 15: case 16: case 17: case 18: case 24: case 27: case 28:
        return 3;
    case 2: case 5: case 9: case 13: case 20: case 21: case 25:
        return 1;
    case 3: case 6: case 10: case 14: case 22: case 26:
        return 2;
    case 0: case 4: case 8: case 11: case 19: case 23:
    default:
        return 0;
    }
}

