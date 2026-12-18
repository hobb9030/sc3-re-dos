/* SC3.EXE 0x21D60-0x21DFF: system_view_pick_radar_planet. */
#include <stdlib.h>

#pragma pack(1)
struct sv_system {
    char pad[0x10];
    short count;                        /* +0x10: planets */
    short pad12;
    short first;                        /* +0x14 */
};
struct sv_planet {
    char pad[0x1C];
    short x, y, r;                      /* +0x1C: on the screen */
    short rx, ry;                       /* +0x22: on the radar */
};
struct sv_fleet {
    short system;                       /* +0x00 */
    char pad2[8];
    int x, y;                           /* +0x0A: 16.16 */
};
#pragma pack()

extern short current_system, dat_0e280a, dat_0e280c, dat_0e280e, dat_0b31ce;
extern char dat_0e2818, dat_0e2819, dat_0e281b, dat_0e281c, dat_0e281f;
extern int dat_0e23fc, dat_0e23d8[];

int mouse_get_state(short *px, short *py);
struct sv_system *system_get(short n);
struct sv_planet *planet_get(short n);
int fleet_count(void);
struct sv_fleet *fleet_get(int n);
char fleet_test_flag(int n, unsigned short flag);
void play_sfx(short n, int loops, void *eos);
void sfx_stop(short n);

int system_view_pick_radar_planet(void)
{
    int mx;
    int my;
    int i;
    int dx;
    int dy;
    struct sv_planet *pl;

    mx = dat_0e280c - 0x76;
    my = dat_0e280a - 0x169;
    for (i = 0; i < dat_0e23fc; i++) {
        pl = planet_get(dat_0e23d8[i]);
        dx = abs(mx - pl->rx);
        dy = abs(my - pl->ry);
        if (dx <= 3 && dy <= 3) {
            dat_0e280e = dat_0e23d8[i];
            return i;
        }
    }
    return -1;
}
