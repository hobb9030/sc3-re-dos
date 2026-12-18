/* Fleets, SC3.EXE 0x2B9B0-0x2D1D2: the growing array of fleets (position on the galaxy map,
   course, side, ships), the starting fleets of the scenario, movement, meetings and arrivals,
   the automatic battle between fleets and saving. Coordinates are 16.16 fixed point. */
#ifndef FLEET_H
#define FLEET_H

#pragma pack(1)
struct ship {
    signed char type;               /* +0x00: race of the ship */
    signed char crew;               /* +0x01 */
    unsigned char b2;               /* +0x02 */
    unsigned char kind;             /* +0x03 */
    struct ship *next;              /* +0x04 */
};

union fleet_flags {
    unsigned short w;
    struct {
        unsigned char b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1;
        unsigned char orbiting : 1; /* 0x0020 */
        unsigned char moving : 1;   /* 0x0040 */
        unsigned char at_planet : 1;/* 0x0080 */
        unsigned char h0 : 7;
        unsigned char used : 1;     /* 0x8000 */
    } b;
    struct {
        unsigned char lo, hi;
    } c;
};

struct fleet {                      /* 0x30 bytes */
    short system;                   /* +0x00 */
    short planet;                   /* +0x02: -1 = in space */
    union fleet_flags flags;        /* +0x04 */
    int target;                     /* +0x06: fleet followed, -1 = none */
    int x, y;                       /* +0x0A */
    int dx, dy;                     /* +0x12: step per time unit */
    int arrive;                     /* +0x1A */
    int depart;                     /* +0x1E: time of the last update */
    signed char side;               /* +0x22 */
    int (*on_arrive)(int fleet, short planet);  /* +0x23 */
    int (*on_meet)(int fleet, int other);       /* +0x27 */
    unsigned char count;            /* +0x2B */
    struct ship *ships;             /* +0x2C */
};

struct fleet_save {                 /* 0x2B bytes: struct fleet up to count */
    short system;
    short planet;
    unsigned short flags;
    int target;
    int x, y;
    int dx, dy;
    int arrive;
    int depart;
    signed char side;
    int on_arrive;                  /* relative to sub_010010 */
    int on_meet;
};

struct ship_save {
    signed char type;
    signed char crew;
    unsigned char b2;
    unsigned char kind;
};

struct fleet_init {                 /* 7 bytes */
    short planet;
    signed char race;
    int count;
};

struct fleet_colony {
    char pad[9];
    signed char side;               /* +0x09 */
};

struct fleet_system {
    char pad[0x16];
    short gx, gy;                   /* +0x16 */
};

struct fleet_planet {
    char pad[0x22];
    short gx, gy;                   /* +0x22: position on the galaxy map */
};

struct fleet_digsite {
    char pad[0x0B];
    unsigned char collected : 1;    /* +0x0B */
};
#pragma pack()

extern int fleet_max;
extern struct fleet *fleet_array;
extern char (*fleet_hook_a)(int fleet);
extern void (*fleet_hook_b)(int fleet, short system);
extern int (*fleet_hook_c)(int a, int b);
extern int (*fleet_hook_d)(int fleet, short planet);
extern struct fleet_init fleet_init_table[47];
extern char encounter_flag;
extern int encounter_fleet;
extern unsigned char battle_matrix[29][29];
extern short current_system, orbit_planet;
extern char dat_0b4880;
extern int world_time;
extern int ship_pool_size;
extern struct ship *ship_pool;

int fixmul(int a, int b);
#pragma aux fixmul = "imul edx" "shrd eax,edx,16" "adc eax,0" parm [eax] [edx] value [eax] modify [edx];
int fixdiv(int a, int b);
#pragma aux fixdiv = "xor eax,eax" "shrd eax,edx,16" "sar edx,16" "idiv ebx" parm [edx] [ebx] value [eax] modify [edx];

void save_write_raw(void *p, unsigned n);
void load_read_raw(void *p, unsigned n);
void sub_010010(void);
void sub_011e70(void);
void sub_011e80(void);
void interface_set_mode(int mode, int b);
void ui_post_event(int type, int arg);
void orbit_enter_planet(short planet);
void galaxy_post_refresh(void);
void system_view_refresh_fleet_window(int fleet);
void system_view_sfx_stop(void);
struct fleet_digsite *digsite_get(short n);
short digsite_find_by_planet(short planet);
signed char race_get_class(signed char r);
struct fleet_system *system_get(short n);
signed char res_dispatch(signed char k, int arg);
struct fleet_planet *planet_get(short n);
void planet_set_flag(short n, unsigned short flag, char on);
int planet_get_system(short n);
char planet_same_system(short a, short b);
short planet_remap_id(short id);
void ship_pool_init(void);
void ship_pool_free(void);
struct ship *ship_free(struct ship *s);
struct ship *fleet_add_ship(int fleet, signed char type, int crew);
void ship_transfer(struct fleet *from, struct fleet *to, struct ship *s);
void ship_remove(int fleet, struct ship *s);
struct ship *fleet_ship_next(int fleet, struct ship *prev);
struct fleet_colony *colony_find(int planet);
int vec_length(int x1, int y1, int x2, int y2);
void race_dialog_start(signed char race, unsigned short node);
int sub_06171c(void);
void play_sfx(short n, int loops, void *eos);

void fleets_init_scenario(void);
void fleets_shutdown(void);
void fleet_set_hook_a(char (*hook)(int fleet));
void fleet_set_hook_b(void (*hook)(int fleet, short system));
void fleet_set_hook_c(int (*hook)(int a, int b));
void fleet_set_hook_d(int (*hook)(int fleet, short planet));
int fleet_count(void);
int fleet_create(short planet, signed char side);
int fleet_get_or_create(short planet, signed char side);
int fleet_duplicate(int n);
void fleet_clear(struct fleet *f);
void fleet_destroy(int n);
void fleet_set_handlers(int n, void *on_arrive, void *on_meet);
char fleet_enter_system(int n, short system);
int fleet_get_speed(int n);
void fleet_set_destination(int n, short planet);
void fleet_hold(int n, int target);
void fleet_set_planet(int n, short planet);
struct fleet *fleet_get(int n);
char fleet_test_flag(int n, unsigned short flag);
void fleet_set_flag(int n, unsigned short flag, char on);
int fleet_get_ship_race(int n);
int fleet_get_side(int n);
void fleet_set_side(int n, signed char side);
int fleet_strength(int n);
int fleet_count_at_system(short system, signed char side);
int fleet_find_orbiting(short planet);
int fleet_find_next_by_planet(short planet, int prev);
int fleet_find_next_docked(short planet, int prev);
char fleet_hostile_present(void);
void fleet_update_all(void);
void encounter_mark(int a, int b);
void encounter_clear(void);
char encounter_is_none(void);
char encounter_is_active(void);
int encounter_get_fleet(void);
char encounter_get_flag(void);
char encounter_is_pending(void);
void fleet_meet(int a, int b);
void fleet_transfer_ships(int from, int to, int max);
void fleet_arrive(int n);
void first_contact_colony(struct fleet_colony *c);
void encounter_start_dialog(int n);
void battle_autoresolve(int a, int b);
char battle_duel_round(struct ship *a, struct ship *b);
void save_chunk_flee(void);
void load_chunk_flee(void);
struct ship *ship_alloc(void);
void fleet_append_ship(struct fleet *f, struct ship *s);
void fleet_set_ships_race(int n, signed char race);
int fleet_split_race(int n, signed char race);
void fleet_move_ship(int from, int to, struct ship *s);
struct ship *fleet_find_ship_type3(void);
char fleet_has_ship_of_race(int n, signed char race);
unsigned char *fleet_tally_ships(void);

#endif
