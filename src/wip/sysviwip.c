/* The view of a star system, drafts: system_view_build_planet_list (0x210B0).
   Differs (13 lines): the original keeps pl in ecx and tests `byte ptr [eax+2]` in memory; here
   the bit is loaded into cl first and pl goes to esi, n to ecx.
   Tried (near round, 24.11): moon as 8 single bits, in a union with a short (as planet.h),
   unsigned short/unsigned/int bit-fields, `flags & 0x80` with char/short flags; `++dat_0e23fc`
   forms, ?: inverted, all declaration orders, n in an inner block, n unsigned/long, int p,
   `(pl = planet_get(p))->moon`, `!= 0`, `== 1`, pic through a local, while loop, the call
   repeated in both branches, unused labels; permute.py 8 rounds (105 -> 101, nothing kept). */
#include "../sprite.h"

#pragma pack(1)
struct sv_icon_ids {                    /* 0x14 bytes, the ids from 0x0B38B4 */
    unsigned small;
    char pad[0x10];
};
struct sv_planet {
    short pad0;
    unsigned char b0 : 7, moon : 1;     /* +0x02 */
    char pad3;
    unsigned pic;                       /* +0x04 */
    char pad8[0x14];
    short r1;                           /* +0x1C */
    short pad1e;
    short r2;                           /* +0x20 */
};
struct sv_system {
    char *name;
};
struct sv_ship {
    signed char type;                   /* +0x00 */
    signed char crew;
    unsigned char b2;
    unsigned char kind;                 /* +0x03: 1 escort */
    struct sv_ship *next;               /* +0x04 */
};
struct sv_fleet {
    char pad[0x2C];
    struct sv_ship *ships;              /* +0x2C */
};
#pragma pack()

extern short current_system;
extern struct sprite dat_0e2000[32], dat_0e24a4[29];
extern struct sv_icon_ids dat_0b38b4[29];
extern short dat_0e2816, dat_0e2810, dat_0e280e, dat_0b30b4;
extern int dat_0e23fc, dat_0e23d8[], dat_0e2408[], dat_0b30b8;
extern char dat_0e281f;
extern unsigned char sv_window_mode;
extern char *dat_0e243c;
extern int sv_window_fleet, dat_0e2444, fleet_column_count;
extern int dat_0e1f18[], dat_0e1e2c[], dat_0e1e30[], dat_0e1d44[];
extern int fleet_grid[6][5];            /* the fleet grid */
extern char dat_0e2448[6][5], fleet_grid_selected[6][5];
extern char dat_0b3138[];

int load_sprite(struct sprite *s, unsigned id);
struct sv_planet *planet_get(short n);
struct sv_system *system_get(short n);
struct sprite *get_cached_picture(unsigned id, unsigned count);
int system_get_first_planet(short n);
int system_get_planet_count(short n);
void widget1_add_n(void *w, int n);
void widget1_set_flags(int w, int f, int on);
char system_is_navigable(void);
int read_picture_header(int id);
void gui_shutdown(void);
char interface_is_mode(char m);
void system_view_rebuild_fleet_grid(void);
void system_view_build_planet_list(void);
void system_view_redraw(void);
void system_view_draw_fleet_window(void);
void system_view_load_planet_frames(short p);

/* the planets of the system, each moon after its planet */
void system_view_build_planet_list(void)
{
    short p;
    int n;
    struct sv_planet *pl;

    dat_0e23fc = -1;
    for (p = dat_0e2816; p <= dat_0e2810; p++) {
        pl = planet_get(p);
        if (pl->moon) {
            dat_0e2408[dat_0e23fc] = p;
        } else {
            n = dat_0e23fc + 1;
            dat_0e23d8[n] = p;
            dat_0e2408[n] = p;
            dat_0e23fc = n;
        }
        get_cached_picture(pl->pic, 1);
    }
    dat_0e23fc++;
}
