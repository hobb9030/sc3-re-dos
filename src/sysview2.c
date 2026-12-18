/* The view of a star system, SC3.EXE 0x21130-0x2152F: system_view_load_planet_frames,
   system_view_open, system_view_close, system_view_refresh_fleet_window,
   system_view_rebuild_fleet_grid. */
#include "sprite.h"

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
extern int dat_0e1f18[], dat_0e1e2c[], dat_0e1e30[], dat_0e1d44[], dat_0e1d48[];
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
struct sv_fleet *fleet_get(int n);
void fleet_grid_clear(char all);
void fleet_build_race_columns(struct sv_fleet *f);
int fleet_grid_find_row(int col, int mode);
int fleet_grid_find_slot(int col);

/* the 32 frames of the turning planet P (-1 = none) */
void system_view_load_planet_frames(short p)
{
    unsigned i;
    struct sv_planet *pl;

    if (p == dat_0b30b4)
        return;
    if (dat_0b30b4 != -1)
        for (i = 0; i < 32; i++)
            sprite_free(&dat_0e2000[i]);
    if (p != -1) {
        pl = planet_get(p);
        for (i = 0; i < 32; i++)
            load_sprite(&dat_0e2000[i], pl->pic + i);
    }
    dat_0b30b4 = p;
    dat_0b30b8 = 0;
}

void system_view_open(void)
{
    struct sv_planet *pl;
    int r;

    widget1_add_n(dat_0b3138, 5);
    widget1_set_flags(0, 2, !system_is_navigable());
    dat_0e281f = 1;
    dat_0e243c = system_get(current_system)->name;
    dat_0e2816 = system_get_first_planet(current_system);
    dat_0e2810 = system_get_planet_count(current_system) + dat_0e2816 - 1;
    pl = planet_get(dat_0e2816);
    r = pl->r1 - pl->r2;
    sv_window_mode = 2;
    dat_0e2444 = r - 2;
    sv_window_fleet = 0;
    dat_0e280e = -1;
    system_view_rebuild_fleet_grid();
    system_view_build_planet_list();
    read_picture_header(0x1910000);
    system_view_redraw();
}

void system_view_close(void)
{
    system_view_load_planet_frames(-1);
    dat_0e280e = -1;
    gui_shutdown();
}

void system_view_refresh_fleet_window(int fleet)
{
    if (interface_is_mode(2) && sv_window_mode > 0 && fleet == sv_window_fleet) {
        system_view_rebuild_fleet_grid();
        system_view_draw_fleet_window();
    }
}

/* the ships of fleet sv_window_fleet laid out in the 6x5 grid, one column (race and kind) after
   another */
void system_view_rebuild_fleet_grid(void)
{
    signed char fr[64], fc[64];
    struct sv_ship *ships;
    int c;
    int row;
    struct sv_fleet *f;
    struct sv_ship *s;
    int j, n, k;

    fleet_grid_clear(0);
    f = fleet_get(sv_window_fleet);
    if (!f) {
        sv_window_fleet = -1;
        sv_window_mode = 0;
        return;
    }
    fleet_build_race_columns(f);
    ships = f->ships;
    for (c = 0; c < fleet_column_count; c++) {
        row = fleet_grid_find_slot(c);
        if (row != -1) {
            j = 0;
            for (s = ships; s; s = s->next) {
                if (s->type == (signed char)dat_0e1f18[c] && s->kind == dat_0e1d48[c]) {
                    fleet_grid[row][j] = (int)s;
                    j++;
                    if (j >= 5) {
                        row++;
                        j = 0;
                    }
                }
            }
        } else if ((row = fleet_grid_find_row(c, 1)) != -1 || (row = fleet_grid_find_row(c, 2)) != -1) {
            j = 4;
            for (s = ships; s; s = s->next) {
                if (s->type == (signed char)dat_0e1f18[c] && s->kind == dat_0e1d48[c]) {
                    fleet_grid[row][j] = (int)s;
                    j--;
                }
            }
        } else {
            n = 0;
            for (row = 0; row < 6; row++) {
                for (j = 0; j < 5; j++) {
                    if (!fleet_grid[row][j]) {
                        fc[n] = j;
                        fr[n] = row;
                        n++;
                    }
                }
            }
            k = 0;
            for (s = ships; s; s = s->next) {
                if (s->type == (signed char)dat_0e1f18[c] && s->kind == dat_0e1d48[c] && k < n) {
                    row = fr[k];
                    j = fc[k];
                    k++;
                    fleet_grid[row][j] = (int)s;
                }
            }
        }
    }
}
