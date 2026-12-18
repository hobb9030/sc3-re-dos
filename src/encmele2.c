/* A battle from an encounter, SC3.EXE 0x14EE0-0x1503F: sub_014ee0, sub_014fb0,
   encounter_run_melee. */
#pragma pack(1)
struct ship {                       /* a ship of a fleet */
    signed char race;
    char alive;                     /* +0x01 */
    char pad2[2];
    struct ship *next;              /* +0x04 */
};

struct fleet {
    char pad0[0x2B];
    char ships_left;                /* +0x2B */
    struct ship *ships;             /* +0x2C */
};

struct ship_class {                 /* melee_classes, 0x16 bytes */
    short f0;
    short cost;                     /* +0x02 */
    char pad4[0x12];
};
#pragma pack()

extern short melee_names[2][25];
extern struct ship *melee_rosters[2][25];
extern struct ship *dat_0e5f18[2][25];  /* the rosters as they were before the battle */
extern short melee_player[2][28];       /* [0] ships in the roster, [1 + class] ships per class */
extern unsigned short dat_0c1690[2];           /* the side of each player */
extern unsigned short melee_score[2];
extern short melee_device[2];
extern short dat_0aef28[];              /* race -> melee class + 1 */
extern short dat_0e0570[2];             /* ships that did not fit */
extern struct ship_class melee_classes[];
extern char dat_0aef62;                 /* battles are skipped */
extern char melee_menu_hidden;

struct fleet *fleet_get(int n);
void ship_remove(int fleet, struct ship *s);
void fleet_destroy(int n);
void play_sfx(short n, int loops, void *eos);
void hyper_melee_screen(void);
void sector_view_reset(unsigned char side);
void sub_014d80(int a, int b);

void sub_014ee0(int a, int b)
{
    struct ship *s;
    unsigned short p, i, j;
    int f;
    char found;

    for (p = 0; p < 2; p++) {
        f = p ? b : a;
        for (i = 0; i < 25; i++) {
            s = dat_0e5f18[p][i];
            if (!s)
                continue;
            found = 0;
            if (s->alive) {
                for (j = 0; j < 25; j++) {
                    if (s == melee_rosters[p][j]) {
                        found = 1;
                        break;
                    }
                }
            }
            if (!found)
                ship_remove(f, s);
        }
        if (!melee_player[p][0] || !fleet_get(f)->ships_left)
            fleet_destroy(f);
    }
}

char sub_014fb0(void)
{
    if (melee_player[0][4] && melee_player[0][0])
        return 1;
    return 0;
}

char encounter_run_melee(int a, int b)
{
    char r;

    if (dat_0aef62) {
        play_sfx(0xE76, 1, 0);
        fleet_destroy(b);
        r = 1;
    } else {
        sub_014d80(a, b);
        melee_menu_hidden = 1;
        hyper_melee_screen();
        r = sub_014fb0();
        sub_014ee0(a, b);
        sector_view_reset(0);
    }
    return r;
}
