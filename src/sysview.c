/* The view of a star system, SC3.EXE 0x20FF0-0x210AF: system_view_load_sprites,
   system_view_free_ship_sprites. */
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

void system_view_load_sprites(void)
{
    int i;

    for (i = 0; i < 32; i++)
        dat_0e2000[i] = sprite_init();
    for (i = 0; i < 29; i++) {
        dat_0e24a4[i] = sprite_init();
        load_sprite(&dat_0e24a4[i], dat_0b38b4[i].small);
    }
}

void system_view_free_ship_sprites(void)
{
    int i;

    for (i = 0; i < 29; i++)
        sprite_free(&dat_0e24a4[i]);
}
