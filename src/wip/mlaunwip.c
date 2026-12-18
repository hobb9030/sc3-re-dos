/* HyperMelee rounds, drafts: melee_launch_next_ship (0x44F50), melee_fleet_generate (0x45310).
   Wave 4 (24.11): melee_launch_next_ship 65 -> 49 lines (--exact): player_input is an array of
   5-byte structs; the class of the chosen ship is read into a local `n` before melee_device is
   stored (the original loads melee_names[player][sel] first); declarations reordered (mp before
   a, b). Left: the kind of input in bl (original: `lea edx, [eax*4]; add edx, eax` and a byte
   register kept over both compares), the store order of net_pending = 0, the ?: argument of
   net_sync_control_state (original: the value in edx, `mov si, [dat_0f84da]; test si, si` on
   one arm, zero-extended dat_0f84da on the other) - a local for it (6 types, if/else or ?:)
   moves the stack slots and is worse. melee_fleet_generate: `short r` declared first gives 116
   exact lines instead of 130 but 100 differing instead of 95 (not kept); a local for
   melee_score[1 - side] (the original keeps it in di over the test and the compare) - worse. */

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
extern struct player_input player_input[2];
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

struct melee_ship *melee_launch_next_ship(int side, short lost)
{
    int player;
    short sel, flag;
    short *mp;
    void *a, *b;
    struct melee_ship *ship, *ret;
    unsigned char kind;
    short n;

    sel = -1;
    key_flush();
    player = (side & 2) >> 1;
    mp = melee_player[player];
    ship = &melee_ships[player];
    if (lost) {
        melee_player[player][ship->cls]--;
        melee_score[player] -= melee_classes[ship->cls - 1].cost;
        melee_names[player][melee_device[player]] = melee_names[player][--melee_player[player][0]];
        if (interface_is_running()) {
            melee_rosters[player][melee_device[player]] = melee_rosters[player][melee_player[player][0]];
            melee_rosters[player][melee_player[player][0]] = 0;
            if (ship->cls == 4)
                *mp = 0;
        }
        melee_names[player][melee_player[player][0]] = -1;
    }
    melee_device[player] = -1;
    if (*mp < 1) {
        ret = 0;
    } else {
        melee_get_player_ships(&a, &b);
        if (a || b)
            melee_battle_background_setup();
        present_screen_cursor();
        net_pending = 1;
        flag = 0;
        kind = player_input[player].kind;
        if (kind == (unsigned char)4) {
            sel = 25;
            melee_ship_select_screen(&sel, &flag, player);
        } else {
            if (kind < (unsigned char)5 && !dat_0c1207) {
                if (!melee_ship_select_screen(&sel, &flag, player) || sel < 0) {
                    net_pending = 0;
                    ret = 0;
                    goto done;
                }
            } else {
                do {
                    do
                        sel = sub_06171c() % 25;
                    while (melee_names[player][sel] < 0);
                } while (interface_is_running() && *mp > 1 && melee_ship_defs[melee_names[player][sel]]->cls == 4);
                melee_ship_select_screen(&sel, &flag, player);
                flag = 1;
            }
            if (link_active && net_send_msg(sel) <= 0) {
                net_pending = 0;
                ret = 0;
                goto done;
            }
        }
        net_pending = 0;
        if (sel < 0 || sel >= 29 || melee_names[player][sel] < 0) {
            ret = 0;
        } else {
            play_sfx(0xF1E, 1, 0);
            n = melee_names[player][sel];
            melee_device[player] = sel;
            *ship = *melee_ship_defs[n];
            melee_queue_ship_clear(side);
            if (link_active) {
                rng_seed_from_time();
                net_sync_control_state(link_kind == (char)3 ? dat_0f84da == 0 : dat_0f84da);
            }
            ship->input = player_input[player].button_state;
            ship->flags |= side;
            melee_spawn_ship(ship, player);
            sfx_stop(-1);
            ret = ship;
        }
    }
done:
    return ret;
}

short melee_fleet_generate(unsigned short side)
{
    unsigned short i, n;
    short r, cls;

    if (player_input[side].kind == (unsigned char)4) {
        clear_screen(0);
        if (!side)
            melee_message_banner(1, dat_0a977c);
        present_screen_cursor();
        r = net_exchange_fleet(side);
        if (r) {
            melee_score[side] = 0;
            for (i = 0; i < melee_player[side][0]; i++)
                melee_score[side] += melee_classes[melee_names[side][i]].cost;
            for (i = 0; i < 25; i++)
                sub_06171c();
        }
        return r;
    }
    if (player_input[side].kind >= (unsigned char)5 && melee_player[side][0] < 1) {
        melee_reset_player_fleet(side);
        n = 0;
        for (i = 0; i < 25; i++) {
            do
                cls = sub_06171c() % 25;
            while (melee_classes[cls].avail == 0);
            if (melee_score[1 - side] && melee_classes[cls].cost + melee_score[side] > melee_score[1 - side])
                break;
            melee_score[side] += melee_classes[cls].cost;
            melee_player[side][cls + 1]++;
            melee_names[side][i] = cls;
            n++;
            if (melee_score[1 - side] && melee_score[1 - side] <= melee_score[side] || n == 25)
                break;
        }
        melee_player[side][0] = n;
        for (; n < 25; n++) {
            sub_06171c();
            melee_names[side][n] = -1;
        }
    }
    if (link_active) {
        clear_screen(0);
        if (!side)
            melee_message_banner(1, dat_0a977c);
        present_screen_cursor();
        r = net_exchange_fleet(side);
        if (r) {
            melee_score[side] = 0;
            for (i = 0; i < melee_player[side][0]; i++)
                melee_score[side] += melee_classes[melee_names[side][i]].cost;
        }
        return r;
    }
    return 1;
}
