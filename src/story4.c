/* Story events, SC3.EXE 0x118F0-0x11B7F: sub_0118f0, sub_011910, sub_011960, sub_0119a0,
   sub_0119c0, sub_011a00, sub_011a30, sub_011aa0, sub_011ad0. */
#pragma pack(1)
struct fleet {
    short system;                   /* +0x00 */
    short planet;                   /* +0x02 */
    unsigned char b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, moving : 1, b7 : 1;   /* +0x04 */
    unsigned char h0 : 1, h1 : 1, h2 : 1, h3 : 1, h4 : 1, h5 : 1, h6 : 1, h7 : 1;       /* +0x05 */
    char pad6[0x1C];
    signed char side;               /* +0x22 */
};
struct colony {
    short planet;                   /* +0x00 */
    char pad2[7];
    signed char side;               /* +0x09 */
};
#pragma pack()

extern short orbit_planet, current_system;
extern char dat_0b4880, dat_0b490d, dat_0b4925;

int fleet_create(short planet, signed char side);
void *fleet_add_ship(int n, signed char type, int crew);
char fleet_enter_system(int n, short system);
void fleet_hold(int n, int target);
void fleet_set_handlers(int n, void *on_arrive, void *on_meet);
void fleet_destroy(int n);
int fleet_count(void);
struct fleet *fleet_get(int n);
signed char fleet_get_ship_race(int n);
char fleet_hostile_present(void);
struct colony *colony_find(short planet);
void colony_set_race(short planet, signed char race);
void colony_reset_priority(short planet, signed char side);
void colony_set_rate_all_race(signed char race, unsigned char which, unsigned char v);
void interface_push(void);
void interface_pop(void);
void race_dialog_start(signed char race, int node);
char race_test_flag(signed char r, unsigned short flag);
void race_set_flag(signed char r, unsigned short flag, char on);
char race_get_class(signed char r);
void race_set_class(signed char r, signed char cls);
void object_mark_used(signed char o);
char choice_is_asked(unsigned short list, unsigned short item);
void set_viewport(int x, int y);
void show_message_by_id(int id);
void sub_013cb0(void);
void sub_013cf0(void);
int sub_06171c(void);
void queue_schedule_event(int (*fn)(void), int delay);
void queue_cancel_event(int (*fn)(void));
char queue_is_scheduled(int (*fn)(void));

int sub_0105a0(void);
int sub_011410(int fleet, int other);
int sub_011480(void);
int sub_0115c0(void);
int sub_011650(void);
int sub_0116b0(void);
int sub_0116d0(void);
int sub_011740(void);
int sub_011780(void);
int sub_011870(void);
int sub_011890(void);
int sub_0119c0(void);
int sub_011a00(void);
int sub_011a30(void);
int sub_011aa0(void);
int sub_011ad0(void);
int sub_011b80(int fleet, int other);
int sub_012040(void);
int __findenvdel(void);
int sub_0121d0(void);
int sub_012220(void);
int sub_012250(void);
int sub_012320(void);
int sub_012380(void);
int sub_012490(void);

int sub_0118f0(void)
{
    race_dialog_start(0xA, 0x4A8);
    return -1;
}

int sub_011910(void)
{
    if (fleet_hostile_present())
        return 0;
    if (!choice_is_asked(0x8C1, 0) && !choice_is_asked(0xDA9, 0))
        race_dialog_start(0, 0x42);
    return -1;
}

void sub_011960(void)
{
    int f;

    f = fleet_create(0x166, 1);
    fleet_add_ship(f, 0x1A, -1);
    fleet_add_ship(f, 0x1A, -1);
    dat_0b4925 = 1;
}

int sub_0119a0(void)
{
    race_dialog_start(0xB, 0xDA9);
    return -1;
}

int sub_0119c0(void)
{
    if (fleet_hostile_present())
        return 0;
    race_dialog_start(0xA, 0x497);
    queue_schedule_event(sub_011a00, 0x1E);
    return -1;
}

int sub_011a00(void)
{
    if (fleet_hostile_present())
        return 0;
    race_dialog_start(0xA, 0x4A1);
    return -1;
}

int sub_011a30(void)
{
    short i;
    struct colony *c;

    for (i = 0; i < (short)0x404; i++) {
        c = colony_find(i);
        if (c && c->side == (signed char)0x18 && c->planet != (short)0x398) {
            colony_set_race(i, 0xC);
            colony_reset_priority(i, 2);
            race_dialog_start(0xB, 0xD15);
            break;
        }
    }
    return sub_06171c() % 20 + 1;
}

int sub_011aa0(void)
{
    if (fleet_hostile_present())
        return 0;
    race_dialog_start(0, 0x33);
    return -1;
}

int sub_011ad0(void)
{
    int f;

    f = fleet_create(0x86, 2);
    fleet_add_ship(f, 4, -1);
    fleet_add_ship(f, 4, -1);
    fleet_add_ship(f, 4, -1);
    fleet_add_ship(f, 4, -1);
    fleet_add_ship(f, 4, -1);
    fleet_add_ship(f, 4, -1);
    fleet_set_handlers(f, 0, sub_011b80);
    fleet_enter_system(f, current_system);
    fleet_hold(f, 0);
    return -1;
}
