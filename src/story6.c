/* Story events, SC3.EXE 0x11FF0-0x1231F: sub_011ff0, sub_012040, sub_012170,
   sub_0121a0, sub_0121d0, __findenvdel, sub_012220, sub_012250, sub_0122a0, sub_0122d0. */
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

char sub_011ff0(void)
{
    int i;
    struct fleet *f;

    for (i = 0; i < fleet_count(); i++) {
        f = fleet_get(i);
        if (f && f->system == current_system && f->side == (signed char)2 && fleet_get_ship_race(i) != (signed char)0x16)
            return 0;
    }
    return 1;
}

int sub_012040(void)
{
    int r, f;
    struct fleet *p;

    if (current_system == (short)0x75) {
        if (++dat_0b4874 >= 3) {
            race_dialog_start(0x17, 0xA82);
            r = -1;
        } else {
            race_dialog_start(0xA, 0x4A4);
            r = 0;
        }
    } else {
        system_reset_contents(0x75);
        system_mark_visited(0x75);
        interface_push();
        sub_013cb0();
        set_viewport(0, 0x50);
        show_message_by_id(0x38F);
        sub_013cf0();
        race_dialog_start(0xB, 0xD09);
        interface_pop();
        queue_schedule_event(sub_012170, 1);
        f = fleet_create(0x2A6, race_get_class(0x11));
        fleet_add_ship(f, 0x11, -1);
        fleet_add_ship(f, 0x11, -1);
        fleet_enter_system(f, 0x75);
        fleet_set_side(f, 1);
        p = fleet_get(f);
        p->x -= 0xF0000;
        p->y -= 0xF0000;
        r = -1;
    }
    return r;
}

int sub_012170(void)
{
    if (current_system == (short)0x75) {
        race_dialog_start(0xA, 0x4C9);
        return -1;
    }
    return 0;
}

int sub_0121a0(void)
{
    if (fleet_hostile_present())
        return 0;
    race_dialog_start(0, 0x70);
    return -1;
}

int sub_0121d0(void)
{
    race_dialog_start(0x1A, 0xBB9);
    return -1;
}

int __findenvdel(void)
{
    if (!dat_0b4888)
        return 0;
    race_dialog_start(0xA, 0x4D0);
    return -1;
}

int sub_012220(void)
{
    digsite_set_flag(digsite_find_by_planet(0x2A6), 1, 0);
    return -1;
}

int sub_012250(void)
{
    queue_schedule_event(sub_0122a0, 3);
    colony_set_rate_all_race(0x13, 0, 0x1E);
    colony_set_rate_all_race(0x13, 3, 0);
    dat_0b48fc++;
    return -1;
}

int sub_0122a0(void)
{
    race_dialog_start(0xB, 0xD0F);
    race_set_flag(0x17, 2, 1);
    return -1;
}

int sub_0122d0(void)
{
    race_dialog_start(0xA, 0x4FF);
    object_consume(0x3D);
    colony_set_rate_all_race(0x13, 0, 0x64);
    colony_set_rate_all_race(0x13, 3, 0x64);
    dat_0b4900 = 1;
    return -1;
}
