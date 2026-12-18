/* Story events, SC3.EXE 0x10D00-0x1126F: callbacks of the event queue (they return the days to
   their next call, 0 to be called again, -1 to leave the queue) and fleet handlers of the plot. */

#pragma pack(1)
struct fleet {
    short system;                   /* +0x00 */
};
#pragma pack()

extern short orbit_planet, current_system;
extern char dat_0b4897, dat_0b4880;
extern int dat_0b486c, dat_0b4870;
extern unsigned dat_0b4878;
extern short dat_0b4856;
extern signed char dat_0ae58a[5];

int fleet_create(short planet, signed char side);
void *fleet_add_ship(int n, signed char type, int crew);
char fleet_enter_system(int n, short system);
void fleet_hold(int n, int target);
void fleet_set_handlers(int n, void *on_arrive, void *on_meet);
void fleet_set_destination(int n, short planet);
void fleet_set_planet(int n, short planet);
void fleet_set_side(int n, signed char side);
void fleet_destroy(int n);
int fleet_count(void);
struct fleet *fleet_get(int n);
signed char fleet_get_ship_race(int n);
void *colony_create(short planet, signed char race, short pop);
void system_reset_contents(short n);
void system_mark_visited(short n);
void system_set_flag(short n, unsigned short flag, char on);
void interface_push(void);
void interface_pop(void);
void race_dialog_start(signed char race, int node);
char race_test_flag(signed char r, unsigned short flag);
char race_get_class(signed char r);
char object_is_absent(signed char o);
void set_viewport(int x, int y);
void show_message_by_id(int id);
void sub_013cb0(void);
void sub_013cf0(void);
void queue_schedule_event(int (*fn)(void), int delay);
void queue_cancel_event(int (*fn)(void));

int sub_010450(void);
int sub_010510(void);
int sub_010df0(void);
int sub_010e20(void);
int sub_010ec0(int fleet, short planet);
int sub_010f00(int fleet, int other);
int sub_011030(void);
int sub_0110f0(int fleet, int other);
int sub_011140(void);
int sub_011220(void);
int sub_011240(void);
int sub_011270(void);
int sub_011480(void);

int sub_010d00(void)
{
    queue_cancel_event(sub_010510);
    if (!dat_0b4897) {
        dat_0b4897 = 1;
        queue_schedule_event(sub_010450, 5);
    }
    if (current_system == (short)0x5E) {
        if (++dat_0b486c >= 3) {
            race_dialog_start(0x17, 0xA82);
            return -1;
        }
        race_dialog_start(0xA, 0x4A4);
        return 0;
    }
    system_reset_contents(0x5E);
    system_mark_visited(0x5E);
    interface_push();
    sub_013cb0();
    set_viewport(0, 0x50);
    show_message_by_id(0x38D);
    sub_013cf0();
    race_dialog_start(0xA, 0x492);
    interface_pop();
    queue_schedule_event(sub_011030, 1);
    queue_schedule_event(sub_010df0, 1);
    queue_schedule_event(sub_010e20, 0xA);
    return -1;
}

int sub_010df0(void)
{
    if (current_system == (short)0x5E) {
        race_dialog_start(0xA, 0x493);
        return -1;
    }
    return 0;
}

int sub_010e20(void)
{
    if (!race_test_flag(0x11, 0x40))
        race_dialog_start(0xB, 0xD0E);
    return -1;
}

void sub_010e50(void)
{
    int i;
    struct fleet *f;

    for (i = 0; i < fleet_count(); i++) {
        f = fleet_get(i);
        if (f && f->system == (short)0x80 && fleet_get_ship_race(i) == (signed char)0x11) {
            fleet_set_planet(i, 0x3E0);
            fleet_set_handlers(i, sub_010ec0, sub_010f00);
            fleet_set_destination(i, 0x2A6);
            break;
        }
    }
    system_set_flag(0x55, 1, 0);
}

int sub_010ec0(int fleet, short planet)
{
    colony_create(planet, 0x11, 0x28);
    fleet_set_handlers(fleet, 0, 0);
    fleet_set_side(fleet, 0);
    return -1;
}

int sub_010f00(int fleet, int other)
{
    fleet_set_destination(fleet, 0x2A6);
    return -1;
}

void event_battle_challenge(signed char race)
{
    int node;

    if ((!dat_0b4880 || race_get_class(race) != (char)2) && race != (signed char)9 && race != (signed char)0xE
        && race != (signed char)0x1A && race != (signed char)0x14 && race != (signed char)0xC
        && (race != (signed char)4 || object_is_absent(0x3B))) {
        switch (++dat_0b4878) {
        case 1:
            node = 0xD05;
            break;
        case 2:
            node = 0xD06;
            break;
        default:
            node = 0xD07;
            break;
        }
        race_dialog_start(0xB, node);
    }
}

int sub_010fa0(void)
{
    race_dialog_start(0xB, 0xD19);
    return -1;
}

int event_icom_gameover(void)
{
    race_dialog_start(0xB, 0xD1A);
    dat_0b4856 = 0xA;
    return -1;
}

int sub_010ff0(void)
{
    race_dialog_start(0xB, 0xD1F);
    return -1;
}

int sub_011010(void)
{
    race_dialog_start(0xA, 0x521);
    return -1;
}

int sub_011030(void)
{
    unsigned i;
    char all;
    int f;

    all = 1;
    for (i = 0; i < 5; i++)
        if (!race_test_flag(dat_0ae58a[i], 1))
            all = 0;
    if (all) {
    f = fleet_create(0x123, 2);
    fleet_add_ship(f, 2, -1);
    fleet_add_ship(f, 2, -1);
    fleet_add_ship(f, 2, -1);
    fleet_set_handlers(f, 0, sub_0110f0);
    fleet_enter_system(f, current_system);
    fleet_hold(f, 0);
    queue_schedule_event(sub_011140, 5);
    return -1;
    }
    return 0;
}

int sub_0110f0(int fleet, int other)
{
    if (other) {
        if (fleet_get(fleet)->system != current_system)
            fleet_enter_system(fleet, current_system);
        fleet_hold(fleet, 0);
    } else {
        race_dialog_start(2, 0xCE);
        fleet_destroy(fleet);
    }
    return -1;
}

int sub_011140(void)
{
    if (current_system == (short)0x2D) {
        if (++dat_0b4870 >= 3) {
            race_dialog_start(0x17, 0xA82);
            return -1;
        }
        race_dialog_start(0xA, 0x4A4);
        return 0;
    }
    system_reset_contents(0x2D);
    system_mark_visited(0x2D);
    interface_push();
    sub_013cb0();
    set_viewport(0, 0x50);
    show_message_by_id(0x38E);
    sub_013cf0();
    race_dialog_start(0xA, 0x4A5);
    interface_pop();
    queue_schedule_event(sub_011240, 1);
    queue_schedule_event(sub_011270, 1);
    queue_schedule_event(sub_011220, 0xC);
    queue_schedule_event(sub_011480, 7);
    return -1;
}

int sub_011220(void)
{
    race_dialog_start(0xA, 0x4D2);
    return -1;
}

int sub_011240(void)
{
    if (current_system != (short)0x2D)
        return 0;
    race_dialog_start(0xA, 0x4A6);
    return -1;
}
