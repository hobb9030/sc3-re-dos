/* A battle from an encounter, drafts: sub_014d80 (0x14D80).
   Rewrite round, 24.11: stays at 58 lines. The loop shapes are the original's (the roster loop is
   `while (c < 25) {...; s = s->next; n++; if (!s) break;}` - a `for (s = f->ships; s && c < 25;
   s = s->next, n++)` puts the test at the bottom, worse); the differences are registers (orig
   n in esi, c in ecx; ours n ecx, c ebx), the spilled CSE temps of the roster stores (orig
   spills (unsigned)n and p*0x32, ours p*0x64 and n*4) and the parameter slots (a [esp], b
   [esp+0Ch]). Tried: search.py --decls (1500 orders: no change), `if (p) f = fleet_get(b);
   else ...` (53 shape lines, 58 exact, a/b slots still wrong), `p == 0 ? a : b`, k as int,
   i as short/int, `> -1`, a local for melee_names[p][i] in the score loop. */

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

void sub_014d80(int a, int b)
{
    int fl;
    struct fleet *f;
    struct ship *s;
    unsigned short n;
    unsigned short i;
    unsigned short p;
    unsigned short c;
    short k;

    sector_view_reset(1);
    for (p = 0; p < 2; p++) {
        n = 0;
        c = 0;
        f = fleet_get(p ? b : a);
        if (f && (s = f->ships) != 0) {
            while (c < 25) {
                k = dat_0aef28[s->race] - 1;
                if (s->alive) {
                    dat_0e5f18[p][n] = s;
                    melee_rosters[p][n] = s;
                    melee_names[p][n] = k;
                    melee_player[p][1 + k]++;
                    c++;
                }
                s = s->next;
                n++;
                if (!s)
                    break;
            }
        }
        dat_0e0570[p] = n - c;
        melee_player[p][0] = c;
    }
    for (p = 0; p < 2; p++) {
        for (i = 0; i < 25; i++) {
            if (melee_names[p][i] >= 0)
                melee_score[p] += melee_classes[melee_names[p][i]].cost;
        }
    }
}
