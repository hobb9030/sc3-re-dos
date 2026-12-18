/* Story events, SC3.EXE 0x11B80-0x11F7F: sub_011b80, sub_011bc0, sub_011d40, sub_011e50,
   sub_011e70, sub_011e80, sub_011ea0, sub_011ec0, sub_011ee0, sub_011f00, sub_011f20, sub_011f50.
   */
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

int sub_011b80(int fleet, int other)
{
    if (other == 0 && object_is_absent(0x3B)) {
        race_dialog_start(4, 0x15A);
        return -1;
    }
    queue_schedule_event(sub_011ad0, 3);
    return 0;
}

void sub_011bc0(int fleet, short sys)
{
    short i;
    struct colony *c;

    if (fleet == 0 && queue_is_scheduled(sub_011d40) && object_is_absent(0x54) && object_test_flag(0x54, 0x40)) {
        for (i = 0; i < (short)0x404; i++) {
            c = colony_find(i);
            if (c && planet_get_system(c->planet) == sys && c->side == (signed char)1) {
                race_dialog_start(0xA, 0x4B0);
                break;
            }
        }
    }
    if (fleet == 0 && sys == (short)0x83 && dat_0b488f) {
        dat_0b488f = 0;
        queue_schedule_event(sub_012b10, 0);
    }
    if (fleet == 0 && system_test_flag(sys, 0x80)) {
        switch (sys) {
        case 0x5E:
            dat_0b4893 = 1;
            break;
        case 0x2D:
            dat_0b4894 = 1;
            break;
        case 0x75:
            dat_0b4895 = 1;
            break;
        }
    }
    if (!race_test_flag(6, 0x40) && fleet == 0 && sys == (short)0xC) {
        for (fleet = 0; fleet < fleet_count(); fleet++)
            if (fleet_get_ship_race(fleet) == (signed char)6)
                fleet_hold(fleet, 0);
    }
    if (fleet == 0 && sys == (short)0x5C && !system_test_flag(sys, 0x200)) {
        system_set_flag(sys, 0x200, 1);
        queue_schedule_event(sub_011ea0, 5);
        queue_schedule_event(sub_011f00, 8);
    }
}

int sub_011d40(void)
{
    int i;
    short j;
    struct fleet *f;
    struct ship *s;
    struct colony *c;

    if (current_system == (short)0x42)
        return 0;
    colony_set_rate_all_race(1, 0, 0);
    for (i = 0; i < fleet_count(); i++) {
        f = fleet_get(i);
        if (f && f->side == 0)
            for (s = f->ships; s; s = s->next)
                if (s->type == (signed char)1)
                    s->crew = 0;
    }
    object_get(1)->amount = 0;
    for (j = 0; j < (short)0x404; j++) {
        c = colony_find(j);
        if (c && c->side == (signed char)1)
            c->pop = 0;
    }
    if (orbit_planet != (short)0x1FD)
        race_dialog_start(1, 0xB3);
    digsite_set_flag(digsite_find_by_planet(0x53), 1, 0);
    if (object_is_absent(0x54)) {
        race_dialog_start(0xB, 0xD17);
        object_mark_used(0x54);
    }
    dat_0b489a = 1;
    queue_schedule_event(sub_012680, 0);
    return -1;
}

int sub_011e50(void)
{
    race_dialog_start(0xA, 0x4D8);
    return -1;
}

int sub_011e70(int fleet, int other)
{
    return (other == 0) - 1;
}

int sub_011e80(int fleet, int other)
{
    if (other == 0)
        race_dialog_start(0x1C, dialog_slot27_topic());
    return -1;
}

int sub_011ea0(void)
{
    race_dialog_start(0xB, 0xD23);
    return -1;
}

int sub_011ec0(void)
{
    race_dialog_start(0xB, 0xD24);
    return -1;
}

int sub_011ee0(void)
{
    race_dialog_start(0xB, 0xD25);
    return -1;
}

int sub_011f00(void)
{
    race_dialog_start(0xB, 0xD26);
    return -1;
}

int sub_011f20(void)
{
    race_dialog_start(0xA, 0x4DC);
    queue_schedule_event(sub_011f50, 2);
    return -1;
}

int sub_011f50(void)
{
    race_dialog_start(0xB, 0xD20);
    object_consume(0x51);
    return -1;
}
