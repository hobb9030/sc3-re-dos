/* The system view, SC3.EXE 0x219E0-0x21C3F: system_view_mouse_state, system_view_marquee. */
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
extern char sv_drag_allowed, dat_0e281a, sv_marquee_active;
extern int sv_drag_x, sv_drag_y;      /* where the drag started */
extern int dat_0e23c0, dat_0e23c4, dat_0e23c8, dat_0e23cc, dat_0e23d0, dat_0e23d4;
extern short dat_0b30be[6][5], dat_0b30fa[6][5];    /* the cells of the fleet window */
extern char fleet_grid_marked[6][5];

int mouse_get_state(short *px, short *py);
struct sv_system *system_get(short n);
struct sv_planet *planet_get(short n);
int fleet_count(void);
struct sv_fleet *fleet_get(int n);
char fleet_test_flag(int n, unsigned short flag);
void play_sfx(short n, int loops, void *eos);
void sfx_stop(short n);

void system_view_mouse_state(void)
{
    short b;

    dat_0e281c = 0;
    dat_0e2818 = 0;
    dat_0e2819 = 0;
    dat_0e281b = 0;
    b = mouse_get_state(&dat_0e280c, &dat_0e280a);
    if (dat_0e281f) {
        if (!b)
            dat_0e281f = 0;
        b = 0;
    }
    if (b != dat_0b31ce) {
        if (b == (short)1)
            dat_0e281c = 1;
        else if (b == (short)2)
            dat_0e2819 = 1;
        if (dat_0b31ce == (short)1)
            dat_0e2818 = 1;
        else if (dat_0b31ce == (short)2)
            dat_0e281b = 1;
    }
    dat_0b31ce = b;
}

/* the cells inside the rectangle dragged from (sv_drag_x, sv_drag_y) to the mouse: marked in
   fleet_grid_marked, their frame in dat_0e23c8..dat_0e23c0, dat_0e23cc..dat_0e23c4; the cell under
   the start of the drag in dat_0e23d4/dat_0e23d0 */
void system_view_marquee(void)
{
    int r;
    int y2;
    int x;
    int j;
    int y1;
    int y;
    int x1;
    char first;
    int x2;

    first = 1;
    if (sv_drag_allowed && dat_0e281a) {
        if (dat_0e280c < sv_drag_x) {
            x1 = dat_0e280c;
            x2 = sv_drag_x;
        } else {
            x1 = sv_drag_x;
            x2 = dat_0e280c;
        }
        if (dat_0e280a < sv_drag_y) {
            y1 = dat_0e280a;
            y2 = sv_drag_y;
        } else {
            y1 = sv_drag_y;
            y2 = dat_0e280a;
        }
        dat_0e23c0 = 0;
        dat_0e23c4 = 0;
        for (r = 0; r < 6; r++) {
            for (j = 0; j < 5; j++) {
                x = dat_0b30be[r][j];
                if (x + 30 >= x1 && x + 30 <= x2 && (y = dat_0b30fa[r][j]) + 20 >= y1 && y + 20 <= y2) {
                    fleet_grid_marked[r][j] = 1;
                    if (first) {
                        dat_0e23c8 = x;
                        dat_0e23cc = y;
                    }
                    if (dat_0b30be[r][j] + 0x3B > dat_0e23c0)
                        dat_0e23c0 = dat_0b30be[r][j] + 0x3B;
                    if (dat_0b30fa[r][j] + 0x27 > dat_0e23c4)
                        dat_0e23c4 = dat_0b30fa[r][j] + 0x27;
                    first = 0;
                } else
                    fleet_grid_marked[r][j] = 0;
                if (abs(dat_0b30be[r][j] + 30 - sv_drag_x) <= 30 && abs(dat_0b30fa[r][j] + 20 - sv_drag_y) <= 20) {
                    dat_0e23d4 = r;
                    dat_0e23d0 = j;
                }
            }
        }
        if ((abs(dat_0e280c - sv_drag_x) >= 6 || abs(dat_0e280a - sv_drag_y) >= 6) && dat_0e23c0)
            sv_marquee_active = 1;
    }
}
