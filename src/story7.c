/* Story events, SC3.EXE 0x12320-0x12D3F: callbacks of the event queue (they return the days to
   their next call, 0 to be called again, -1 to leave the queue) and fleet handlers of the plot. */

#pragma pack(1)
struct ship {
    signed char type;               /* +0x00 */
    signed char crew;               /* +0x01 */
    char pad2[2];
    struct ship *next;              /* +0x04 */
};
struct fleet {
    short system;                   /* +0x00 */
    char pad2[0x2A];
    struct ship *ships;             /* +0x2C */
};
struct colony {
    short planet;                   /* +0x00 */
    char pad2[7];
    signed char side;               /* +0x09 */
};
#pragma pack()

extern short orbit_planet, current_system;
extern char dat_0b4880, dat_0b488f, dat_0b4890, dat_0b4908, dat_0b4910, dat_0b492b;
extern int dat_0b4904;

int fleet_create(short planet, signed char side);
void *fleet_add_ship(int n, signed char type, int crew);
char fleet_enter_system(int n, short system);
void fleet_hold(int n, int target);
void fleet_set_flag(int n, unsigned short flag, char on);
void fleet_set_side(int n, signed char side);
void fleet_set_handlers(int n, void *on_arrive, void *on_meet);
void fleet_set_destination(int n, short planet);
void fleet_destroy(int n);
int fleet_count(void);
struct fleet *fleet_get(int n);
signed char fleet_get_ship_race(int n);
char fleet_hostile_present(void);
char fleet_has_ship_of_race(int n, signed char race);
void ship_remove(int n, struct ship *s);
void battle_autoresolve(int a, int b);
struct colony *colony_find(short planet);
signed char colony_get_race(short planet);
void colony_clear(short planet);
void planet_mark_explored(short n);
void planet_set_flag(short n, unsigned short flag, char on);
void system_set_flag(short n, unsigned short flag, char on);
void system_mark_visited(short n);
void interface_push(void);
void interface_pop(void);
char interface_is_running(void);
void interface_stop(void);
void race_dialog_start(signed char race, int node);
char race_test_flag(signed char r, unsigned short flag);
void race_set_class(signed char r, signed char cls);
char race_met_enough(void);
char object_is_absent(signed char o);
char object_test_flag(signed char o, unsigned short flag);
void object_mark_used(signed char o);
char choice_is_asked(unsigned short list, unsigned short item);
void set_viewport(int x, int y);
void show_message_by_id(int id);
void delay_ticks(int n);
void game_over_show(short n);
void sub_013cb0(void);
void sub_013cf0(void);
void sub_013ff0(int n);
void queue_schedule_event(int (*fn)(void), int delay);
void queue_cancel_event(int (*fn)(void));

int sub_0115c0(void);
int sub_0121a0(void);
int sub_0123c0(void);
int sub_012430(int fleet, int other);
int sub_012450(void);
int sub_0124e0(void);
int sub_012810(void);
int sub_012830(void);
int sub_0128e0(void);
int sub_012900(void);
int sub_012a10(int fleet, int other);
int sub_012af0(void);
int sub_012b10(void);
int sub_012be0(int fleet, int other);
int sub_012c90(void);
int sub_012cd0(void);

int sub_012320(void)
{
    if (fleet_hostile_present())
        return 0;
    if (dat_0b4880) {
        race_dialog_start(0xA, 0x490);
        return -1;
    }
    return 0x82;
}

int sub_012360(void)
{
    race_dialog_start(0xB, 0xDAC);
    return -1;
}

int sub_012380(void)
{
    race_dialog_start(0xA, 0x4D5);
    queue_schedule_event(sub_0123c0, 1);
    queue_schedule_event(sub_012450, 0xA);
    return -1;
}

int sub_0123c0(void)
{
    if (orbit_planet != (short)0xD5)
        return 0;
    dat_0b4904 = fleet_create(0x2D0, 2);
    fleet_add_ship(dat_0b4904, 0x15, -1);
    fleet_enter_system(dat_0b4904, 0x1D);
    fleet_set_destination(dat_0b4904, 0xD5);
    fleet_set_handlers(dat_0b4904, 0, sub_012430);
    return -1;
}

int sub_012430(int fleet, int other)
{
    if (other == 0) {
        queue_cancel_event(sub_012450);
        sub_012450();
        return -1;
    }
    return 0;
}

int sub_012450(void)
{
    race_dialog_start(0x14, 0x8E9);
    fleet_destroy(dat_0b4904);
    dat_0b4904 = -1;
    queue_cancel_event(sub_0123c0);
    return -1;
}

int sub_012490(void)
{
    if (fleet_hostile_present() || !race_test_flag(0x1B, 0x40))
        return 0;
    race_dialog_start(0, 0x68);
    queue_schedule_event(sub_0124e0, 0x14);
    return -1;
}

int sub_0124e0(void)
{
    race_dialog_start(0xA, 0x513);
    return -1;
}

int sub_012500(void)
{
    race_dialog_start(0xA, 0x515);
    return -1;
}

int sub_012520(int a, int b)
{
    signed char ra, rb;

    ra = fleet_get_ship_race(a);
    rb = fleet_get_ship_race(b);
    if (!dat_0b4880 && (ra == (signed char)4 || rb == (signed char)4) && a && b) {
        battle_autoresolve(a, b);
    } else {
        if (dat_0b492b || !object_is_absent(0x50))
            return 0;
        if (!((ra == (signed char)0x1A || rb == (signed char)0x1A) && (ra == (signed char)0x1B || rb == (signed char)0x1B)))
            return 0;
        race_set_class(0x1A, 0);
        race_set_class(0x1B, 0);
        interface_push();
        sub_013cb0();
        set_viewport(0, 0);
        show_message_by_id(0x397);
        sub_013cf0();
        race_dialog_start(0xB, 0xD1C);
        dat_0b492b = 1;
        object_mark_used(0x50);
        interface_pop();
    }
    return -1;
}

int sub_012610(void)
{
    race_dialog_start(0xA, 0x50D);
    return -1;
}

void sub_012630(void)
{
    int i;
    struct fleet *f;

    for (i = 0; i < fleet_count(); i++) {
        f = fleet_get(i);
        if (f && f->system == (short)0x2E && fleet_get_ship_race(i) == (signed char)2)
            fleet_set_flag(i, 0x200, 1);
    }
}

int sub_012680(void)
{
    if (colony_get_race(orbit_planet) != (signed char)1)
        return 0;
    race_dialog_start(0xA, object_test_flag(0x54, 0x40) && object_is_absent(0x54) ? 0x4B0 : 0x4B2);
    return -1;
}

int sub_0126e0(void)
{
    race_dialog_start(0xA, 0x51B);
    return -1;
}

int sub_012700(void)
{
    race_dialog_start(0xA, 0x4FD);
    return -1;
}

int sub_012720(void)
{
    race_dialog_start(0xB, 0xD1D);
    return -1;
}

int sub_012740(void)
{
    race_dialog_start(0x10, 0x6D7);
    return -1;
}

int sub_012760(void)
{
    race_dialog_start(0x14, 0x998);
    return -1;
}

int sub_012780(void)
{
    race_dialog_start(0x1C, 0xCF5);
    return -1;
}

void sub_0127a0(void)
{
    int i, f;

    system_set_flag(0x5C, 1, 0);
    system_mark_visited(0x5C);
    planet_mark_explored(0x2D0);
    f = fleet_create(0x2D0, 0);
    for (i = 0; i < 5; i++)
        fleet_add_ship(f, 0x14, 0);
    queue_schedule_event(sub_012810, 0xA);
}

int sub_012810(void)
{
    queue_schedule_event(sub_012830, 1);
    return -1;
}

int sub_012830(void)
{
    race_dialog_start(0xA, 0x539);
    return -1;
}

char sub_012850(int fleet, short sys)
{
    if (fleet == 0 && sys == (short)0x83 && !dat_0b4908) {
        if (!fleet_has_ship_of_race(fleet, 0x14)) {
            race_dialog_start(0xA, 0x53F);
            return 0;
        }
        if (!choice_is_asked(0x541, 0))
            race_dialog_start(0xA, 0x541);
        if (!dat_0b4908)
            queue_schedule_event(sub_0128e0, 0);
    }
    return 1;
}

int sub_0128c0(void)
{
    race_dialog_start(0xB, 0xD1B);
    return -1;
}

int sub_0128e0(void)
{
    race_dialog_start(0xB, 0xD21);
    return -1;
}

int sub_012900(void)
{
    race_dialog_start(0xB, 0xD12);
    dat_0b4910 = 1;
    return -1;
}

int sub_012920(void)
{
    interface_push();
    sub_013cb0();
    set_viewport(0, 0x50);
    show_message_by_id(0x396);
    sub_013cf0();
    interface_pop();
    return -1;
}

int sub_012960(void)
{
    int i, f;

    f = fleet_create(0x2A6, 1);
    for (i = 0; i < 0xC; i++)
        fleet_add_ship(f, 0x11, -1);
    fleet_set_side(f, 1);
    fleet_set_flag(f, 0x200, 1);
    fleet_enter_system(f, current_system);
    fleet_hold(f, 0);
    fleet_set_handlers(f, 0, sub_012a10);
    queue_schedule_event(sub_012af0, 8);
    queue_schedule_event(sub_012b10, 0xA);
    return -1;
}

int sub_012a10(int fleet, int other)
{
    if (other == 0) {
        race_dialog_start(0x11, 0x7EA);
        return -1;
    }
    return 0;
}

int sub_012a30(void)
{
    short i;
    int n;
    struct fleet *f;
    struct ship *s, *next;

    race_dialog_start(0x11, 0x7F1);
    for (i = 0; i < (short)0x404; i++)
        if (colony_find(i)->side == (signed char)0x11)
            colony_clear(i);
    for (n = 1; n < fleet_count(); n++) {
        f = fleet_get(n);
        if (f)
            for (s = f->ships; s; s = next) {
                next = s->next;
                if (s->type == (signed char)0x11)
                    ship_remove(n, s);
            }
    }
    object_mark_used(0xF);
    planet_set_flag(0x2A6, 2, 0);
    system_set_flag(0x55, 4, 0);
    return -1;
}

int sub_012af0(void)
{
    race_dialog_start(0, 0x56);
    return -1;
}

int sub_012b10(void)
{
    int i, f;

    if (current_system == (short)0x83) {
        dat_0b488f = 0;
        f = fleet_create(0x3F5, 3);
        for (i = 0; i < 0xF; i++)
            fleet_add_ship(f, 9, -1);
        fleet_set_handlers(f, 0, sub_012be0);
        fleet_set_flag(f, 0x200, 1);
        fleet_hold(f, 0);
        interface_push();
        sub_013cb0();
        set_viewport(0, 0);
        show_message_by_id(0x390);
        sub_013cf0();
        dat_0b4890 = 1;
        interface_pop();
        return -1;
    }
    dat_0b488f = 1;
    race_dialog_start(0xB, 0xD2A);
    return -1;
}

int sub_012be0(int fleet, int other)
{
    if (other) {
        fleet_destroy(other);
        sub_0115c0();
    } else {
        race_dialog_start(9, 0x42D);
        if (interface_is_running()) {
            interface_push();
            sub_013cb0();
            set_viewport(0, 0);
            show_message_by_id(0x391);
            sub_013cf0();
            race_dialog_start(9, 0x42E);
            interface_pop();
            queue_schedule_event(sub_012900, 5);
            queue_schedule_event(sub_012c90, 0xA);
            queue_schedule_event(sub_0121a0, 0x5A);
            queue_schedule_event(sub_012cd0, 0x64);
        }
    }
    return -1;
}

int sub_012c90(void)
{
    if (race_met_enough()) {
        race_dialog_start(0xB, 0xD27);
    } else {
        race_dialog_start(0xB, 0xD28);
        queue_schedule_event(sub_012c90, 0xA);
    }
    return -1;
}

int sub_012cd0(void)
{
    interface_push();
    sub_013cb0();
    set_viewport(0, 0x50);
    if (race_met_enough()) {
        show_message_by_id(0x394);
        delay_ticks(0x3E8);
        sub_013cf0();
        sub_013ff0(1);
        interface_stop();
    } else {
        show_message_by_id(0x393);
        sub_013cf0();
        game_over_show(7);
    }
    interface_pop();
    return -1;
}
