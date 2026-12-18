/* Story events, SC3.EXE 0x11890-0x118EF: sub_011890. Only the dialog depends on
   race_test_flag(0x19, 1); race_set_flag(0x19, 2, 1) and colony_set_rate_all_race(0x19, 0, 0x46)
   run always. */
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

int sub_011890(void)
{
    if (race_test_flag(0x19, 1))
        race_dialog_start(0xB, 0xD0B);
    race_set_flag(0x19, 2, 1);
    colony_set_rate_all_race(0x19, 0, 0x46);
    return -1;
}
