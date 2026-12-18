/* The players of HyperMelee, SC3.EXE 0x2EEC0-0x2F90F: rng_seed_from_time, load_player_configs.
   The two jump tables of load_player_configs come before it, after rng_seed_from_time.
   load_player_configs reads the lines PLAYER1 and PLAYER2 of LEGEND.INI: the first value names
   a device of melee_devices (keyboards, joystick, mouse, serial link, modem, computer...), the
   others its settings - the five keys of a keyboard (names of key_names, '_' for a space; an
   unknown name keeps the default key), the joystick calibration (values 2-3 at least 1, 4-5 at
   most 400), the mouse axes ('A' absolute, 'R' relative), the serial port (1-4) and speed (1200,
   2400, 9600, 14400, 19200, 28800, else 9600), the modem ('A' answer, 'D' dial the number that
   follows). A player without a line gets keyboard 1 or 2 and the default choices of the menu.
   The result is 2. */
#pragma pack(1)
struct player_input {               /* 5 bytes */
    void *buttons;
    unsigned char kind;             /* 1-3 human, 4 remote, 5-7 computer; 0xFF none */
};
struct melee_device {               /* 10 bytes */
    char *name;
    void *buttons;
    unsigned char kind;             /* +0x08 */
    char link;                      /* +0x09: 1 serial, 2 modem */
};
#pragma pack()

extern int rng_seed;
extern struct player_input player_input[2];
extern struct melee_device melee_devices[11];
extern char *key_names[0x80];
extern int player_keys[2][5];
extern int default_keys[2][5];
extern short joy_cal[2][4];
extern char joy_present[2];
extern char mouse_rel_x, mouse_rel_y;
extern int serial_port, serial_baud, modem_mode;
extern char modem_number[];
extern char link_kind;
extern short dat_0c15f2;
extern char dat_0c15f4[2], dat_0c15f6[2], dat_0c15f8[2];
extern unsigned char player_category[2];
extern char dat_0c131c[];           /* "PLAYER1", "PLAYER2": 8 bytes apart */

long time(long *t);
void sub_061740(int seed);
void ini_rewind(void);
int ini_find_next(char *key, int index, char *out, int outmax);
int ini_get_next(char *key, int index, char *out, int outmax);
int atoi(char *s);
int sub_06e8bc(char *a, char *b);
unsigned int strlen(char *s);
#pragma intrinsic(strlen)          /* the original inlines it (repne scasb) */
char *strcpy(char *d, char *s);
void player1_button_state(void);
void player2_button_state(void);
unsigned char player_category_from_device(unsigned short n);

void rng_seed_from_time(void)
{
    long t;

    time(&t);
    rng_seed = t;
    if (rng_seed == 1)
        rng_seed *= 2;
    sub_061740(rng_seed);
}

int load_player_configs(void)
{
    char v[128];
    unsigned short p, d, k, i, n;

    for (p = 0; p < 2; p++) {
        player_input[p].buttons = 0;
        player_input[p].kind = 0xFF;
    }
    p = 0;
    dat_0c15f2 = 0;
    ini_rewind();
    for (;;) {
        if (ini_find_next(dat_0c131c + p * 8, 1, v, 0x80) == -1) {
            if (!dat_0c15f4[p])
                dat_0c15f4[p] = 1;
            if (!dat_0c15f6[p])
                dat_0c15f6[p] = 7;
            if (!dat_0c15f8[p])
                dat_0c15f8[p] = p == 0 ? 0 : 2;
            if (player_input[p].kind == 0xFF) {
                player_input[p].kind = 1;
                player_input[p].buttons = p == 0 ? player1_button_state : player2_button_state;
                player_category[p] = player_category_from_device(p);
            }
            ini_rewind();
            if (++p == 2)
                return 2;
            continue;
        }
        for (d = 0; d < 11; d++)
            if (sub_06e8bc(v, melee_devices[d].name) == 0)
                break;
        if (d == 11)
            goto next;
        if (melee_devices[d].link == 2 || melee_devices[d].link == 1) {
            if (ini_find_next(dat_0c131c + p * 8, 2, v, 0x80) != -1 && !dat_0c15f8[p]) {
                serial_port = atoi(v);
                if ((unsigned)serial_port < 1 || (unsigned)serial_port > 4)   /* unsigned: -1 -> 1 */
                    serial_port = 1;
            }
            if (ini_find_next(dat_0c131c + p * 8, 3, v, 0x80) != -1 && !dat_0c15f8[p]) {
                serial_baud = atoi(v);
                switch (serial_baud) {
                case 1200:
                case 2400:
                case 9600:
                case 14400:
                case 19200:
                case 28800:
                    break;
                default:
                    serial_baud = 9600;
                }
            }
            if (melee_devices[d].link != 2) {
                if (player_input[p].kind == 0xFF)
                    modem_mode = 3;
                goto done;
            }
            if (ini_find_next(dat_0c131c + p * 8, 4, v, 0x80) == -1)
                goto done;
            switch (v[0]) {
            case 'A':
            case 'a':
                if (!dat_0c15f8[p])
                    modem_mode = 2;
                dat_0c15f2 = 2;
                break;
            case 'D':
            case 'd':
                if (!dat_0c15f8[p])
                    modem_mode = 1;
                dat_0c15f2 = 1;
                strcpy(modem_number, v + 1);
                break;
            default:
                if (!dat_0c15f8[p])
                    modem_mode = 2;
                dat_0c15f2 = 2;
                modem_number[0] = 0;
            }
            goto done;
        }
        switch (melee_devices[d].kind) {
        case 1:
            for (k = 0; k < 5; k++) {
                if (ini_find_next(dat_0c131c + p * 8, k + 2, v, 0x80) == -1)
                    break;
                n = strlen(v);
                for (i = 0; i < n; i++)
                    if (v[i] == '_')
                        v[i] = ' ';
                for (i = 0; i < 0x80 && sub_06e8bc(v, key_names[i]) != 0; i++)
                    ;
                switch (k) {
                case 0:
                    if (i == 0x80)
                        i = default_keys[p][0];
                    player_keys[p][0] = i;
                    break;
                case 1:
                    if (i == 0x80)
                        i = default_keys[p][1];
                    player_keys[p][1] = i;
                    break;
                case 2:
                    if (i == 0x80)
                        i = default_keys[p][2];
                    player_keys[p][2] = i;
                    break;
                case 3:
                    if (i == 0x80)
                        i = default_keys[p][3];
                    player_keys[p][3] = i;
                    break;
                case 4:
                    if (i == 0x80)
                        i = default_keys[p][4];
                    player_keys[p][4] = i;
                    break;
                }
            }
            break;
        case 2:
            if (ini_find_next(dat_0c131c + p * 8, 2, v, 0x80) != -1) {
                if (p == 0) {
                    if (atoi(v) < 2)
                        joy_cal[0][2] = 1;
                    else
                        joy_cal[0][2] = atoi(v);
                } else {
                    if (atoi(v) < 2)
                        joy_cal[1][2] = 1;
                    else
                        joy_cal[1][2] = atoi(v);
                }
            }
            if (ini_find_next(dat_0c131c + p * 8, 3, v, 0x80) != -1) {
                if (p == 0) {
                    if (atoi(v) < 2)
                        joy_cal[0][3] = 1;
                    else
                        joy_cal[0][3] = atoi(v);
                } else {
                    if (atoi(v) < 2)
                        joy_cal[1][3] = 1;
                    else
                        joy_cal[1][3] = atoi(v);
                }
            }
            if (ini_find_next(dat_0c131c + p * 8, 4, v, 0x80) != -1) {
                if (p == 0) {
                    if (atoi(v) < 400)
                        joy_cal[0][0] = atoi(v);
                    else
                        joy_cal[0][0] = 400;
                } else {
                    if (atoi(v) < 400)
                        joy_cal[1][0] = atoi(v);
                    else
                        joy_cal[1][0] = 400;
                }
            }
            if (ini_find_next(dat_0c131c + p * 8, 5, v, 0x80) != -1) {
                if (p == 0) {
                    if (atoi(v) < 400)
                        joy_cal[0][1] = atoi(v);
                    else
                        joy_cal[0][1] = 400;
                } else {
                    if (atoi(v) < 400)
                        joy_cal[1][1] = atoi(v);
                    else
                        joy_cal[1][1] = 400;
                }
            }
            joy_present[p] = 1;
            break;
        case 3:
            if (ini_find_next(dat_0c131c + p * 8, 2, v, 0x80) != -1)
                switch (v[0]) {
                case 'R':
                case 'r':
                    mouse_rel_y = 1;
                    break;
                default:
                    mouse_rel_y = 0;
                }
            if (ini_find_next(dat_0c131c + p * 8, 3, v, 0x80) != -1)
                switch (v[0]) {
                case 'A':
                case 'a':
                    mouse_rel_x = 0;
                    break;
                default:
                    mouse_rel_x = 1;
                }
            break;
        }
    done:
        if (player_input[p].kind == 0xFF) {
            player_input[p].buttons = melee_devices[d].buttons;
            player_input[p].kind = melee_devices[d].kind;
            link_kind = melee_devices[d].link;
            player_category[p] = player_category_from_device(p);
        }
        switch (melee_devices[d].kind) {
        case 1:
        case 2:
        case 3:
            if (!dat_0c15f4[p])
                dat_0c15f4[p] = melee_devices[d].kind;
            break;
        case 4:
            if (!dat_0c15f8[p])
                dat_0c15f8[p] = link_kind = melee_devices[d].link;
            break;
        case 5:
        case 6:
        case 7:
            if (!dat_0c15f6[p])
                dat_0c15f6[p] = melee_devices[d].kind;
            break;
        }
    next:
        ini_get_next(dat_0c131c + p * 8, 1, v, 0x80);
    }
}
