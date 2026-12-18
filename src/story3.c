/* Story events, SC3.EXE 0x11270-0x1188F: sub_011270, sub_011410, sub_011480, sub_0115c0,
   sub_011650, sub_0116b0, sub_0116c0, sub_0116d0, sub_011740, sub_011780, sub_0117b0, sub_011840,
   sub_011870. */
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

int sub_011270(void)
{
    int f;

    if (current_system != (short)0x2D)
        return 0;
    f = fleet_create(0x147, 2);
    fleet_add_ship(f, 0xD, -1);
    fleet_add_ship(f, 0xD, -1);
    fleet_add_ship(f, 0xD, -1);
    fleet_add_ship(f, 0xD, -1);
    fleet_add_ship(f, 0xD, -1);
    fleet_add_ship(f, 2, -1);
    fleet_add_ship(f, 2, -1);
    fleet_add_ship(f, 4, -1);
    fleet_add_ship(f, 4, -1);
    fleet_add_ship(f, 8, -1);
    fleet_add_ship(f, 8, -1);
    fleet_add_ship(f, 8, -1);
    fleet_add_ship(f, 8, -1);
    fleet_add_ship(f, 8, -1);
    fleet_add_ship(f, 5, -1);
    fleet_add_ship(f, 5, -1);
    fleet_add_ship(f, 0x14, -1);
    fleet_add_ship(f, 0x14, -1);
    fleet_set_handlers(f, 0, sub_011410);
    fleet_enter_system(f, current_system);
    fleet_hold(f, 0);
    if (queue_is_scheduled(sub_011480)) {
        queue_cancel_event(sub_011480);
        sub_011480();
    }
    return -1;
}

int sub_011410(int fleet, int other)
{
    if (other) {
        fleet_destroy(other);
        fleet_enter_system(fleet, current_system);
        fleet_hold(fleet, 0);
    } else {
        interface_push();
        sub_013cb0();
        set_viewport(0, 0x50);
        show_message_by_id(0x38B);
        sub_013cf0();
        race_dialog_start(0xD, 0x5E3);
        interface_pop();
    }
    return -1;
}

int sub_011480(void)
{
    dat_0b4880 = 1;
    queue_schedule_event(sub_0115c0, 1);
    queue_schedule_event(sub_011650, 1);
    queue_schedule_event(sub_011740, 3);
    queue_schedule_event(sub_011890, 0xA);
    queue_schedule_event(sub_0119c0, 0x14);
    queue_schedule_event(sub_011ad0, 0x28);
    queue_schedule_event(sub_011a30, 0x46);
    queue_schedule_event(sub_011aa0, 0x5A);
    queue_schedule_event(sub_012040, 0x64);
    queue_schedule_event(sub_012250, 0x6E);
    queue_schedule_event(__findenvdel, 0x73);
    if (queue_is_scheduled(sub_012320)) {
        queue_cancel_event(sub_012320);
        queue_schedule_event(sub_012320, 0x82);
    }
    queue_schedule_event(sub_0121d0, 0x8C);
    queue_schedule_event(sub_012220, 0xA0);
    queue_schedule_event(sub_012380, 0xAA);
    queue_schedule_event(sub_012490, 0xE6);
    if (current_system != (short)0x2D)
        race_dialog_start(0xB, 0xD22);
    queue_cancel_event(sub_0105a0);
    return -1;
}

int sub_0115c0(void)
{
    int i, j;
    struct fleet *f, *g;

    for (i = 0; i < fleet_count(); i++) {
        f = fleet_get(i);
        if (f && f->side && f->h1 && !f->moving) {
            for (j = 0; j < fleet_count(); j++) {
                g = fleet_get(j);
                if (g && !g->side && fleet_get_ship_race(j) != (signed char)0x14 && g->system == f->system) {
                    fleet_hold(i, j);
                    break;
                }
            }
        }
    }
    return 0;
}

int sub_011650(void)
{
    if (fleet_hostile_present())
        return 0;
    interface_push();
    race_dialog_start(0xB, 0xD12);
    interface_pop();
    race_set_flag(0x16, 2, 1);
    queue_schedule_event(sub_0116b0, 0x14);
    return -1;
}

int sub_0116b0(void)
{
    queue_cancel_event(sub_0116d0);
    sub_0116d0();
    return -1;
}

int sub_0116c0(void)
{
    return -1;
}

int sub_0116d0(void)
{
    if (fleet_hostile_present())
        return 0;
    interface_push();
    race_dialog_start(0xB, 0xD13);
    object_mark_used(0x14);
    race_set_class(0x16, 2);
    dat_0b490d = 1;
    sub_013cb0();
    set_viewport(0, 0x50);
    show_message_by_id(0x395);
    sub_013cf0();
    interface_pop();
    return -1;
}

int sub_011740(void)
{
    if (fleet_hostile_present())
        return 0;
    race_dialog_start(0xA, 0x4BF);
    queue_schedule_event(sub_011780, 1);
    return -1;
}

int sub_011780(void)
{
    if (fleet_hostile_present())
        return 0;
    race_dialog_start(0xB, 0xD0A);
    return -1;
}

int sub_0117b0(void)
{
    if (orbit_planet != (short)0x220)
        return 0;
    interface_push();
    sub_013cb0();
    set_viewport(0, 0x50);
    show_message_by_id(0x398);
    sub_013cf0();
    race_dialog_start(7, 0x6AB);
    interface_pop();
    if (race_get_class(0xF) == (char)2 && race_get_class(7))
        return 0;
    fleet_add_ship(0, 7, -1);
    return -1;
}

int sub_011840(void)
{
    race_dialog_start(0xB, 0xD11);
    queue_schedule_event(sub_011870, 1);
    return -1;
}

int sub_011870(void)
{
    race_dialog_start(0xA, 0x49E);
    return -1;
}
