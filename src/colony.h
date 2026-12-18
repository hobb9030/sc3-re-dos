/* Colonies, SC3.EXE 0x2D6D0-0x2EA23: a growing array of 0x50-byte records; every colony
   divides its population between 12 actions by priorities and runs them in one of 4 phase
   orders: mining (raw), refining (material), RU, building facilities, research, storing an
   artifact, building ships. */
#ifndef COLONY_H
#define COLONY_H

#pragma pack(1)
struct colony {                     /* 0x50 bytes */
    short planet;                   /* +0x00: -1 = deleted */
    short a, b;                     /* +0x02 */
    unsigned short flags;           /* +0x06 */
    signed char side;               /* +0x08 */
    signed char race;               /* +0x09 */
    signed char ship_race;          /* +0x0A */
    signed char eff;                /* +0x0B: percent */
    int growth;                     /* +0x0C: to 10000 */
    short pop;                      /* +0x10 */
    int raw;                        /* +0x12 */
    int material;                   /* +0x16 */
    int ru;                         /* +0x1A */
    signed char stored_object;      /* +0x1E: -1 = none */
    signed char building;           /* +0x1F: facility being built, -1 = none */
    unsigned char prio[12];         /* +0x20 */
    unsigned char level[12];        /* +0x2C */
    unsigned char rate[4];          /* +0x38 */
    int progress_ship;              /* +0x3C */
    int progress_store;             /* +0x40 */
    int progress_build;             /* +0x44 */
    int progress_research;          /* +0x48 */
    int research;                   /* +0x4C */
};

struct build_entry {                /* 10 bytes */
    unsigned char max;
    int base;
    int step;
    signed char prio;
};

struct colony_init {                /* 10 bytes */
    short planet;
    signed char race;
    char pad3;
    short pop;
    short a, b;
};

struct colony_stats {               /* 0x3390 bytes */
    unsigned char n[3][132][29];    /* colonies by side (2, 1, 0), system, race */
    int ru[3][132];
    unsigned char objects[132];     /* stored artifacts and dig sites with an object */
};

struct col_race {
    char pad[5];
    int r5, r9, rd;                 /* +0x05 */
};

struct col_planet {
    char pad[0x10];
    int p10, p14, p18;              /* +0x10 */
};

struct col_digsite {
    short planet;                   /* +0x00 */
    char pad2[4];
    signed char object;             /* +0x06 */
    char pad7[4];
    unsigned short flags;           /* +0x0B */
};
#pragma pack()

extern struct build_entry build_table[12];
extern int (*colony_hook)(struct colony *c);
extern int colony_count;
extern struct colony *colony_list;
extern int colony_time;
extern signed char colony_schedule[4][12];
extern struct colony_init colony_init_table[26];
extern int colony_dt, colony_phase;
extern short orbit_planet;
extern int world_time;

char interface_is_mode(char mode);
void ui_post_event(int type, int arg);
void save_write_raw(void *p, unsigned n);
void load_read_raw(void *p, unsigned n);
void system_view_refresh_fleet_window(int fleet);
struct col_digsite *digsite_get(short n);
short digsite_capacity(void);
struct col_race *race_get(signed char r);
signed char race_get_class(signed char r);
void object_set_flag(signed char o, unsigned short flag, char on);
char object_test_flag(signed char o, unsigned short flag);
signed char res_dispatch(signed char k, int arg);
void research_points_add(int n);
void resource_pool_add(int n);
void object_consume(signed char o);
struct col_planet *planet_get(short n);
void planet_set_flag(short n, unsigned short flag, char on);
int planet_get_system(short n);
int planet_get_x(short n);
int fleet_get_or_create(short planet, signed char side);
void *fleet_add_ship(int fleet, signed char type, int crew);
short melee_rand(char a);
int sub_06171c(void);
void play_sfx(short n, int loops, void *eos);

void colony_set_hook(int (*hook)(struct colony *c));
void colonies_init_scenario(void);
void colonies_free(void);
struct colony *colony_create(short planet, signed char race, short pop);
void colony_clear(short planet);
struct colony *colony_find(short planet);
char colony_is_player_active(void);
char colony_test_flag(short planet, unsigned short flag);
void colony_set_flag(short planet, unsigned short flag, char on);
void colony_adjust_rate_all_race(signed char race, int delta);
void colony_set_rate_all_race(signed char race, unsigned char which, unsigned char v);
void colony_set_rate(short planet, unsigned char which, unsigned char v);
void colony_reset_priority(short planet, signed char side);
signed char colony_get_side(short planet);
signed char colony_get_race(short planet);
void colony_set_race(short planet, signed char race);
int colony_can_host_object(short planet);
void colony_store_object(short planet, signed char object);
char colony_has_facility(short planet);
int colony_get_production(short planet);
void colony_sub_production(short planet, int n);
void colony_add_production(short planet, int n);
void colony_collect_ru(void);
void colony_collect_research(void);
void colony_collect_stored_object(void);
int colony_apply_rate7(short planet);
int colony_apply_rate0(short planet);
struct colony_stats *galaxy_stats_build(void);
int colony_build_cost(struct colony *c, unsigned char k);
int build_action_cost(unsigned char k, unsigned char level);
void colony_apportion_points(struct colony *c, int *points);
void production_advance(void);
void colony_production_tick(struct colony *c);
void colony_run_action(struct colony *c, int *points, int action);
int colony_pick_action(struct colony *c);
void save_chunk_colo(void);
void load_chunk_colo(void);

#endif
