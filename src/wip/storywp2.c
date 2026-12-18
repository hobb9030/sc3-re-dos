/* Story events, drafts: sub_011f80 (0x11F80), sub_011fb0 (0x11FB0).
   sub_011f80: the original loads `mov edx, 0CFDh` after the call of colony_get_race, wcc386
   schedules it before the call (into the latency of the movsx argument load). An argument-less
   call keeps it after. Tried without effect: comma expressions, a local for the race/node,
   `?:`/if/switch/label/volatile around the call, other prototypes of colony_get_race and
   race_dialog_start (int node).
   sub_011fb0: the bytes match; its initialiser {0x1A2, 0x389} is at 0x10310, the start of
   the module 0x10310-0x12D40: it either needs the whole module in one file or a names.csv
   entry for 0x10310 and an `extern` copy (as melee_menubar_setup). */

#pragma pack(1)
struct ship {
    signed char type;               /* +0x00 */
    signed char crew;               /* +0x01 */
    char pad2[2];
    struct ship *next;              /* +0x04 */
};
struct fleet {
    short system;                   /* +0x00 */
    char pad2[8];
    int x, y;                       /* +0x0A */
    char pad12[0x10];
    signed char side;               /* +0x22 */
    char pad23[9];
    struct ship *ships;             /* +0x2C */
};
struct colony {
    short planet;                   /* +0x00 */
    char pad2[7];
    signed char side;               /* +0x09 */
    char padA[6];
    short pop;                      /* +0x10 */
};
struct planet {
    char pad[3];
    unsigned char b0 : 1, b1 : 1, b2 : 1, b3 : 1; /* +0x03 */
};
struct object {
    char pad[0x0A];
    int amount;                     /* +0x0A */
};
#pragma pack()

extern short orbit_planet, current_system;
extern char dat_0b488f, dat_0b4893, dat_0b4894, dat_0b4895, dat_0b4888, dat_0b489a, dat_0b4900;
extern int dat_0b4874, dat_0b48fc;

int fleet_create(short planet, signed char side);
void *fleet_add_ship(int n, signed char type, int crew);
char fleet_enter_system(int n, short system);
void fleet_hold(int n, int target);
void fleet_set_side(int n, signed char side);
int fleet_count(void);
struct fleet *fleet_get(int n);
signed char fleet_get_ship_race(int n);
char fleet_hostile_present(void);
struct colony *colony_find(short planet);
signed char colony_get_race(short planet);
void colony_set_rate_all_race(signed char race, unsigned char which, unsigned char v);
short planet_get_system(short n);
char system_test_flag(short n, unsigned short flag);
void system_set_flag(short n, unsigned short flag, char on);
void system_reset_contents(short n);
void system_mark_visited(short n);
short digsite_find_by_planet(short planet);
void digsite_set_flag(short n, unsigned short flag, char on);
void interface_push(void);
void interface_pop(void);
void race_dialog_start(signed char race, unsigned short node);
char race_test_flag(signed char r, unsigned short flag);
void race_set_flag(signed char r, unsigned short flag, char on);
char race_get_class(signed char r);
char object_is_absent(signed char o);
char object_test_flag(signed char o, unsigned short flag);
struct object *object_get(signed char o);
struct planet *planet_get(short n);
void object_mark_used(signed char o);
void object_consume(signed char o);
unsigned short dialog_slot27_topic(void);
void set_viewport(int x, int y);
void show_message_by_id(int id);
void sub_013cb0(void);
void sub_013cf0(void);
void queue_schedule_event(int (*fn)(void), int delay);
char queue_is_scheduled(int (*fn)(void));

int sub_011ad0(void);
int sub_011d40(void);
int sub_011ea0(void);
int sub_011f00(void);
int sub_011f50(void);
int sub_012170(void);
int sub_0122a0(void);
int sub_012680(void);
int sub_012b10(void);

int sub_011f80(void)
{
    colony_get_race(orbit_planet);
    race_dialog_start(0x1C, 0xCFD);
    return -1;
}

/* the two planets are in a local array: wcc386 keeps its initial value in the code, at the start
   of the module (0x10310) */
char sub_011fb0(void)
{
    short p[2] = { 0x1A2, 0x389 };
    int i;
    struct planet *q;

    for (i = 0; i < 2; i++) {
        q = planet_get(p[i]);
        if (q && q->b3)
            return 0;
    }
    return 1;
}
