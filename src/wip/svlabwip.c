/* The system view, drafts: system_view_draw_planet_labels (0x22450). From SC3.EXE 0x22450-0x2263B: the labels of the planets - a leader line from each
   named planet (or one with a colony) to its name above, moons stacked under their planet - and
   the name of the system.
   Rewrite round (24.11): 56 -> 39 lines. The flags byte as bitfields (named, moon) gives the
   original's `test dl, 80h` / `test dh, 2`; the moon's leader x computed into x (not a separate
   t, as the original shares esi); `int top; int moons;` declared in that order. Left: x and moons
   land in edx/esi where the original has esi/edi (it never keeps a value in edx here), and the
   last 0x256 - text_width() - 4 is scheduled differently. Tried: x/y short/unsigned (worse, y
   short 37 but `mov cx` instead of the movsx), the 120 orders of the int locals, top/moons
   order in the else, `top > t`, `?:` (worse); permute.py 8 rounds (nothing kept). */

#pragma pack(1)
struct sv_planet {
    char pad0[2];
    unsigned char f0 : 1;               /* +0x02 */
    unsigned char named : 1;            /* 2 named */
    unsigned char f2 : 5;
    unsigned char moon : 1;             /* 0x80 a moon */
    char pad3[5];
    char *name;                         /* +0x08 */
    char padC[0x10];
    short x, y, r;                      /* +0x1C */
};
struct sv_colony {
    char pad[9];
    signed char side;                   /* +0x09 */
};
#pragma pack()

extern short dat_0e2816, dat_0e2810;
extern int cursor_h;
extern char *dat_0e243c;                /* the name of the system */
extern char *dat_0b35cc[];              /* race names */
extern char dat_0a6234[];

void *load_font(int n);
struct sv_planet *planet_get(short n);
struct sv_colony *colony_find(short planet);
int set_color(short c);
int move_to(short x, short y);
int line_to(short x, short y);
int sprintf(char *buf, char *fmt, ...);
char *strcpy(char *d, char *s);
#pragma intrinsic(strcpy)
int text_width(unsigned char *s);
void sub_015b10(int x, int y, int color, char *s);

void system_view_draw_planet_labels(void)
{
    char buf[0x50];
    int top;
    int moons;
    int x;
    int y;
    int t;
    short p, lx;
    struct sv_planet *pl;
    struct sv_colony *c;

    load_font(2);
    moons = 0;
    for (p = dat_0e2816; p <= dat_0e2810; p++) {
        pl = planet_get(p);
        if (pl->moon) {
            moons++;
            x = pl->x - pl->r - 4;
            if (x < top)
                top = x;
        } else {
            moons = 0;
            top = pl->x - pl->r - 4;
        }
        x = pl->x - pl->r - 2;
        y = pl->y;
        if (pl->named) {
            if (pl->name == 0) {
                c = colony_find(p);
                if (c == 0)
                    continue;
            }
            set_color(0xF);
            move_to(x, y);
            lx = top - moons * 2;
            line_to(lx, y);
            line_to(lx, 0x2A - (short)moons * (short)cursor_h);
            line_to(top + 8, 0x2A - (short)moons * (short)cursor_h);
            if (pl->name)
                strcpy(buf, pl->name);
            else
                sprintf(buf, dat_0a6234, dat_0b35cc[c->side]);
            sub_015b10(top + 0xA, 0x28 - moons * cursor_h, 0xF, buf);
        }
    }
    load_font(1);
    sub_015b10(0x256 - text_width(dat_0e243c) - 4, 3, 0xF, dat_0e243c);
}
