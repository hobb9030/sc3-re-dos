/* A battle from an encounter, SC3.EXE 0x14CD0-0x14D7F: sector_view_reset. */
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

void sector_view_reset(unsigned char side)
{
    unsigned short p, i;

    for (p = 0; p < 2; p++) {
        for (i = 0; i < 25; i++) {
            melee_names[p][i] = -1;
            melee_rosters[p][i] = 0;
            dat_0e5f18[p][i] = 0;
        }
        for (i = 0; i < 27; i++)
            melee_player[p][1 + i] = 0;
        dat_0c1690[p] = side;
        melee_score[p] = 0;
        melee_device[p] = -1;
    }
}
