/* HyperMelee rounds, SC3.EXE 0x45600-0x456AB: melee_start_round. */
#pragma pack(1)
struct ship_class {                 /* 0x16 bytes */
    short avail;
    unsigned short cost;            /* +0x02 */
    char pad4[0x12];
};

struct melee_ship {                 /* 0x5A bytes */
    unsigned short cls;
    char pad2[0x27];
    unsigned short flags;           /* +0x29 */
    char pad2b[0x14];
    void *input;                    /* +0x3F */
    char pad43[0x17];
};

struct player_input {               /* 5 bytes */
    void *button_state;
    unsigned char kind;
};
#pragma pack()

extern short melee_player[2][0x1C];
extern short melee_device[2];
extern short melee_names[2][25];
extern unsigned short melee_score[2];
extern struct ship_class melee_classes[];
extern struct melee_ship *melee_ship_defs[];
extern struct melee_ship melee_ships[2];
extern void *melee_rosters[2][25];
extern unsigned char player_input[2][5];   /* struct player_input: function, kind */
extern char net_pending, dat_0c1207, link_kind;
extern short link_active;
extern unsigned short melee_state;
extern char dat_0a977c[];
extern unsigned short dat_0f84da;

void key_flush(void);
char interface_is_running(void);
void melee_get_player_ships(void **a, void **b);
void melee_battle_background_setup(void);
void present_screen_cursor(void);
char melee_ship_select_screen(short *sel, short *flag, unsigned short player);
int sub_06171c(void);
short net_send_msg(unsigned short v);
void play_sfx(short n, int loops, void *eos);
void melee_queue_ship_clear(int side);
void rng_seed_from_time(void);
char net_sync_control_state(char master);
void melee_spawn_ship(struct melee_ship *ship, unsigned short player);
void sfx_stop(short n);
int clear_screen(short color);
void melee_message_banner(int kind, char *s);
short net_exchange_fleet(unsigned short side);
void melee_reset_player_fleet(unsigned short side);
struct melee_ship *melee_launch_next_ship(int side, short lost);
short melee_fleet_generate(unsigned short side);

char melee_start_round(struct melee_ship **ships)
{
    struct melee_ship *s;

    if (melee_state == 0) {
        if (!melee_fleet_generate(0))
            return 0;
        if (!melee_fleet_generate(1))
            return 0;
        if (melee_player[0][0] == 0 || melee_player[1][0] == 0)
            return 0;
        if (link_active)
            melee_state = 1;
    }
    s = melee_launch_next_ship(1, 0);
    if (!s)
        return 0;
    ships[0] = s;
    s = melee_launch_next_ship(2, 0);
    if (!s)
        return 0;
    ships[1] = s;
    melee_state = 1;
    return 1;
}
