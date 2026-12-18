/* Game state, SC3.EXE 0x28F10-0x2913F: quest planets, races met, the cost of colonies that
   join the player. */

#pragma pack(1)
struct quest {                      /* 3 bytes */
    short planet;
    char state;
};

struct fleet_join {
    short system;                   /* +0x00 */
    char pad[0x2A];
    char *owner;                    /* +0x2C */
};
#pragma pack()

extern struct quest quest_table[9];
extern short race_met[29];
extern int join_cost;
extern short orbit_planet, current_system;

void planet_set_flag(short n, unsigned short flag, char on);
char planet_test_flag(short n, unsigned short flag);
signed char colony_get_race(int colony);
char colony_test_flag(int colony, int flag);
void colony_set_flag(int colony, int flag, int on);
void colony_reset_priority(int colony, int priority);
int  ru_get(void);
void ru_spend(int n);
int  fleet_count(void);
struct fleet_join *fleet_get(int n);
signed char fleet_get_ship_race(int n);
void fleet_set_side(int n, signed char side);

char quests_all_done(void)
{
    int i;
    char c;

    for (i = 0; i < 9; i++) {
        c = quest_table[i].state;
        if (c != (char)1)
            return 0;
    }
    return c;
}

void race_set_met(signed char r)
{
    race_met[r] = 1;
}

char race_is_met(signed char r)
{
    return race_met[r] == (short)1;
}

int race_met_count(void)
{
    int i, n;

    n = 0;
    for (i = 0; i < 29; i++)
        if (race_met[i] == (short)1)
            n++;
    return n;
}

int race_met_enough(void)
{
    return race_met_count() >= 13;
}

void orbit_planet_mark(void)
{
    planet_set_flag(orbit_planet, 0x4000, 1);
}

char quest_any_planet_marked(void)
{
    int i;
    char r;

    for (i = 0; i < 9; i++)
        if ((r = planet_test_flag(quest_table[i].planet, 0x4000)) != 0)
            return 1;
    return r;
}

char quest_all_planets_marked(void)
{
    int i;
    char r;

    for (i = 0; i < 9; i++)
        if ((r = planet_test_flag(quest_table[i].planet, 0x4000)) == 0)
            return r;
    return 1;
}

void cost_add(int n)
{
    join_cost += n;
}

int cost_get(short colony)
{
    return join_cost;
}

char can_afford(short colony)
{
    return ru_get() >= cost_get(colony);
}

char colonies_side5_all_flagged(void)
{
    short c;
    char r;

    for (c = 0; c < (short)0x404; c++)
        if (colony_get_race(c) == (signed char)5 && (r = colony_test_flag(c, 1)) == 0)
            return r;
    return 1;
}

void colony_join_side5(short c)
{
    struct fleet_join *f;
    int i;

    if (colony_get_race(c) == (signed char)5) {
        ru_spend(cost_get(c));
        colony_reset_priority(c, 0);
        colony_set_flag(c, 1, 1);
        for (i = 1; i < fleet_count(); i++)
            if (fleet_get_ship_race(i) == (signed char)5) {
                f = fleet_get(i);
                if (f && f->owner != 0 && *f->owner == (char)5 && current_system == f->system)
                    fleet_set_side(i, 0);
            }
    }
    cost_add(5000);
}
