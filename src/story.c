/* Story events, SC3.EXE 0x10320-0x10CFF: callbacks of the event queue (they return the days to
   their next call, 0 to be called again, -1 to leave the queue) and fleet handlers of the plot. */
#pragma pack(1)
struct fleet {
    short system;                   /* +0x00 */
    short planet;                   /* +0x02: -1 = in space */
    unsigned char flags : 7, at_planet : 1; /* +0x04 */
};
struct st_colony {
    short planet;                   /* +0x00 */
    char pad2[7];
    signed char side;               /* +0x09 */
    char padA[0x10];
    int production;                 /* +0x1A */
};
#pragma pack()

extern short orbit_planet;
extern unsigned digsites_started;
extern int dat_0b487c;
extern char dat_0b4897, dat_0b48c8, dat_0b48c9, dat_0b48cc, dat_0b48e9;
extern int dat_0b4930, dat_0b4934;
extern signed char dat_0ae578[9];
extern short dat_0ae582[4];
extern char dat_0e5750[];
extern char dat_0a0004[];               /* "another " */
extern char dat_0a0010[];
extern char dat_0a0014[];               /* "Sir, we've received %sdistress call from" */

int fleet_create(short planet, signed char side);
void *fleet_add_ship(int n, signed char type, int crew);
char fleet_enter_system(int n, short system);
void fleet_hold(int n, int target);
void fleet_set_flag(int n, unsigned short flag, char on);
void fleet_set_handlers(int n, void *on_arrive, void *on_meet);
void fleet_set_destination(int n, short planet);
void fleet_destroy(int n);
int fleet_count(void);
struct fleet *fleet_get(int n);
signed char fleet_get_ship_race(int n);
char fleet_hostile_present(void);
signed char planet_richest_owner(int sys);
int colony_get_production(short planet);
void colony_sub_production(short planet, int n);
void colony_add_production(short planet, int n);
struct st_colony *colony_find(short planet);
char *planet_format_name(short n);
int planet_get_system(short n);
char planet_test_flag(short n, unsigned short flag);
void battle_autoresolve(int a, int b);
char choice_is_asked(unsigned short list, unsigned short item);
void race_dialog_start(signed char race, int node);
char race_test_flag(signed char r, unsigned short flag);
char object_is_absent(signed char o);
void object_consume(signed char o);
char *artifact_transport_to_surface(unsigned char mode);
void set_viewport(int x, int y);
void show_message_by_id(int id);
void sub_013cb0(void);
void sub_013cf0(void);
int sprintf(char *buf, char *fmt, ...);
void sub_019420(int (*fn)(void), int delay);
void queue_schedule_event(int (*fn)(void), int delay);
void queue_cancel_event(int (*fn)(void));
char queue_is_scheduled(int (*fn)(void));

int sub_0103e0(void);
int sub_010400(void);
int sub_010450(void);
int sub_010470(void);
int sub_010510(void);
int sub_0105a0(void);
int sub_010660(int fleet, short planet);
int sub_010720(int fleet, int other);
int sub_0109f0(void);
int sub_010a10(void);
int sub_010a30(void);
int sub_010a40(void);
int sub_010a80(void);
int sub_010ac0(void);
int sub_010b00(void);
int sub_010b40(void);
int sub_010b80(void);
int sub_010c50(void);
int sub_010ca0(void);
int sub_010d00(void);
int sub_011840(void);
int sub_012320(void);
int sub_012610(void);
int sub_012700(void);
int sub_012720(void);

void sub_010320(void)
{
    sub_013cb0();
    set_viewport(0, 0x50);
    show_message_by_id(0x389);
    show_message_by_id(0x385);
    show_message_by_id(0x387);
    show_message_by_id(0x38A);
    show_message_by_id(0x386);
    show_message_by_id(0x388);
    sub_013cf0();
    queue_schedule_event(sub_010510, 0);
    queue_schedule_event(sub_010c50, 0);
    queue_schedule_event(sub_0103e0, 1);
    queue_schedule_event(sub_010400, 2);
    queue_schedule_event(sub_010470, 0x14);
    queue_schedule_event(sub_0105a0, 0x1E);
    queue_schedule_event(sub_010d00, 0x64);
}

int sub_0103e0(void)
{
    race_dialog_start(0xB, 0xD00);
    return -1;
}

int sub_010400(void)
{
    int f;

    f = fleet_create(0x86, 2);
    fleet_add_ship(f, 4, -1);
    fleet_enter_system(f, 0x3D);
    fleet_hold(f, 0);
    return -1;
}

char sub_0104e0(void);

int sub_010450(void)
{
    if (!sub_0104e0())
        return 0;
    race_dialog_start(0, 0);
    return -1;
}

int sub_010470(void)
{
    int i, f;

    for (i = 0; i < fleet_count(); i++)
        if (fleet_get_ship_race(i) == (signed char)4 && fleet_get(i)->planet == (short)0x1F1)
            return 0x14;
    f = fleet_create(0x1F1, 2);
    fleet_add_ship(f, 4, -1);
    fleet_set_flag(f, 0x200, 1);
    return 0x14;
}

char sub_0104e0(void)
{
    unsigned i;
    char all;

    all = 1;
    for (i = 0; i < 9; i++)
        if (!race_test_flag(dat_0ae578[i], 1))
            all = 0;
    return all;
}

int sub_010510(void)
{
    if (!sub_0104e0()) {
        if (++dat_0b487c < 0xF)
            return 0;
        dat_0b487c = 0;
        race_dialog_start(0xB, 0xD29);
        return 0;
    }
    if (!dat_0b4897) {
        dat_0b4897 = 1;
        queue_schedule_event(sub_010450, 5);
    }
    if (object_is_absent(0x3B)) {
        queue_cancel_event(sub_010d00);
        queue_schedule_event(sub_010d00, 1);
        return -1;
    }
    return 0;
}

int sub_0105a0(void)
{
    int f, i, best;
    short planet;
    struct st_colony *c;

    f = fleet_create(0x166, 1);
    fleet_add_ship(f, 0x1A, -1);
    fleet_add_ship(f, 0x1A, -1);
    fleet_add_ship(f, 0x1A, -1);
    fleet_set_handlers(f, sub_010660, sub_010720);
    planet = 0x22D;
    best = 0;
    for (i = 0; i < 0x404; i++) {
        c = colony_find(i);
        if (c->side == (signed char)0xF && best < c->production) {
            best = c->production;
            planet = c->planet;
        }
    }
    fleet_enter_system(f, planet_get_system(planet));
    fleet_set_destination(f, planet);
    return 0xA;
}

int sub_010660(int fleet, short planet)
{
    int n;

    if (planet == -1) {
        fleet_destroy(fleet);
    } else {
        n = colony_get_production(planet) / 2;
        colony_sub_production(planet, n);
        colony_add_production(0x324, n / 2);
        dat_0b48e9 = 1;
        sprintf(dat_0e5750, dat_0a0014, dat_0b4930 ? dat_0a0004 : dat_0a0010, planet_format_name(planet));
        race_dialog_start(0xB, 0xD14);
        dat_0b4930++;
        fleet_set_destination(fleet, -1);
    }
    return -1;
}

int sub_010720(int fleet, int other)
{
    struct fleet *f;

    if (other == 0) {
        race_dialog_start(0x1A, 0xC00);
        if (++dat_0b4934 == 3)
            queue_cancel_event(sub_0105a0);
    } else {
        f = fleet_get(other);
        if (f->at_planet)
            sub_010660(fleet, f->planet);
        battle_autoresolve(fleet, other);
    }
    return -1;
}

int sub_010780(int fleet, unsigned short planet)
{
    if (fleet == 0) {
        switch (planet) {
        case 0x5C:
            if (dat_0b48c9 && !dat_0b48cc && !queue_is_scheduled(sub_012720) && !queue_is_scheduled(sub_012700)) {
                queue_schedule_event(sub_012700, 1);
                queue_schedule_event(sub_012720, 5);
            }
            break;
        case 0x2BE:
            if (!queue_is_scheduled(sub_011840) && !choice_is_asked(0xD11, 0))
                queue_schedule_event(sub_011840, 1);
            break;
        }
    }
    return 0;
}

char sub_010820(void)
{
    switch (digsites_started) {
    case 0:
        sub_019420(sub_010a40, 5);
        break;
    case 1:
        sub_019420(sub_010a30, 5);
        break;
    }
    switch (orbit_planet) {
    case 0x53:
    case 0xDB:
    case 0x177:
    case 0x19B:
    case 0x202:
    case 0x235:
    case 0x285:
    case 0x2D3:
    case 0x314:
        if (!planet_test_flag(orbit_planet, 0x1000) && !object_is_absent(0x45)) {
            race_dialog_start(0xA, 0x4D3);
            return 0;
        }
        if (!object_is_absent(0x45)) {
            race_dialog_start(0xA, orbit_planet == (short)0x53 ? 0x4F5 : orbit_planet == (short)0xDB ? 0x4FB : 0x4D3);
            return 0;
        }
        if (orbit_planet == (short)0x53)
            sub_019420(sub_0109f0, 3);
        else if (orbit_planet == (short)0xDB)
            sub_019420(sub_010a10, 3);
        break;
    case 0x5C:
        if (dat_0b48c8 && object_is_absent(0x4C)) {
            race_dialog_start(0xB, 0xDAA);
            artifact_transport_to_surface(1);
            return 0;
        }
        race_dialog_start(0xB, 0xDAB);
        return 0;
    case 0x156:
        sub_019420(sub_012610, 1);
        break;
    }
    return 1;
}

int sub_0109f0(void)
{
    race_dialog_start(0xA, 0x4F6);
    return -1;
}

int sub_010a10(void)
{
    race_dialog_start(0xA, 0x4FC);
    return -1;
}

int sub_010a30(void)
{
    return -1;
}

int sub_010a40(void)
{
    if (fleet_hostile_present())
        return 0;
    race_dialog_start(0xA, 0x47F);
    queue_schedule_event(sub_010a80, 0xA);
    return -1;
}

int sub_010a80(void)
{
    if (fleet_hostile_present())
        return 0;
    race_dialog_start(0xA, 0x481);
    queue_schedule_event(sub_010ac0, 0x14);
    return -1;
}

int sub_010ac0(void)
{
    if (fleet_hostile_present())
        return 0;
    race_dialog_start(0xA, 0x484);
    queue_schedule_event(sub_010b00, 0xA);
    return -1;
}

int sub_010b00(void)
{
    if (fleet_hostile_present())
        return 0;
    race_dialog_start(0xA, 0x487);
    queue_schedule_event(sub_010b40, 0xA);
    return -1;
}

int sub_010b40(void)
{
    if (fleet_hostile_present())
        return 0;
    race_dialog_start(0xA, 0x48B);
    queue_schedule_event(sub_010b80, 0xA);
    return -1;
}

int sub_010b80(void)
{
    if (fleet_hostile_present())
        return 0;
    race_dialog_start(0xA, 0x48F);
    queue_schedule_event(sub_012320, 0x64);
    return -1;
}

int sub_010bc0(void)
{
    race_dialog_start(0xA, 0x54C);
    object_consume(0x5B);
    return -1;
}

char sub_010bf0(void)
{
    switch (orbit_planet) {
    case 0x53:
    case 0xDB:
    case 0x177:
    case 0x19B:
    case 0x202:
    case 0x235:
    case 0x285:
    case 0x2D3:
    case 0x314:
        return 0;
    }
    return 1;
}

int sub_010c50(void)
{
    int i;
    short sys;

    for (i = 1; i < fleet_count(); i++) {
        if (fleet_get_ship_race(i) == (signed char)4) {
            sys = fleet_get(i)->system;
            if (!planet_richest_owner(sys))
                return 0;
        }
    }
    queue_schedule_event(sub_010ca0, 5);
    return -1;
}

int sub_010ca0(void)
{
    int i, f;

    race_dialog_start(0xA, 0x4A2);
    for (i = 0; i < 4; i++) {
        f = fleet_create(dat_0ae582[i], 2);
        fleet_add_ship(f, 4, -1);
        fleet_set_flag(f, 0x200, 1);
    }
    return -1;
}
