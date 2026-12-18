/* Galaxy map, drafts: galaxy_map_filter_key (0x20A90, matches, but the jump table of the next
   function follows it), galaxy_map_handle_event (0x20BC0).
   From SC3.EXE 0x20A90-0x20FEB: the name filter typed on the keyboard and the events of the map - opening and closing it, the timer, the star under the mouse, a click on the compass (turns
   the map), on the map (shows the route, a second click flies there if the fuel is enough), the
   buttons of the panel.
   galaxy_map_handle_event, rewrite round (24.11): 54 (unchanged). Most of the lines are
   register choices for the constant 1 the original loads before calls (`mov bh, 1; mov esi, 1`
   around hide_mouse_cursor, ecx/edi elsewhere) and the block of `case 1..5: dat_0b2f2c = 1`
   of the panel switch: the original keeps it as its own block (immediate store) before the
   epilogue and puts the four interface_set_mode cases after it, falling into one call; ours
   merges that block with the hide_mouse_cursor tail. break/return forms of the inner switch
   compile the same; permute.py found 52 only with `(int)dat_0b2f30 == -1` and
   `(int)sub_015ae0(...)` casts (not kept). */

#pragma pack(1)
struct gm_star {                        /* 6 bytes */
    short x, y, z;
};
struct gm_event {
    int type;                           /* +0x00 */
    int key;                            /* +0x04 */
    int id;                             /* +0x08: the widget */
    short x, y;                         /* +0x0C: the mouse */
};
struct point {
    short x, y;
};
#pragma pack()

extern short current_system, orbit_planet, dat_0b2f30, dat_0e1cba, dat_0e1cbc, dat_0e1cbe, dat_0e1cc0;
extern struct gm_star *dat_0e1568;
extern char dat_0b2f32;
extern int dat_0b2f2c, dat_0b2f3c, dat_0b30b0;
extern char dat_0e1558[];               /* the name filter, up to 8 letters */
extern void *dat_0e1564, *dat_0e1560;

char *system_display_name(short n);
int str_prefix_match(char *s, char *prefix);
int tolower(int c);
int toupper(int c);
int mouse_get_state(short *px, short *py);
char sub_015ae0(struct point p, int x1, int y1, int x2, int y2);
char system_test_flag(short n, unsigned short flag);
void system_set_flag(short n, unsigned short flag, char on);
int system_distance(short a, short b);
int resource_pool_get(void);
void resource_pool_spend(int n);
char fleet_enter_system(int n, short system);
void play_sfx(short n, int loops, void *eos);
int get_ticks(void);
void interface_set_mode(int m);
void hide_mouse_cursor(void);
void set_cursor_arrow(void);
void free(void *p);
void *fleet_tally_ships(void);
void *galaxy_stats_build(void);
void galaxy_map_open(void);
void galaxy_map_close(void);
void galaxy_map_update(void);
void galaxy_project_stars(void);

/* a key typed on the map: a letter extends the name filter if some system matches, backspace
   shortens it */
void galaxy_map_filter_key(int key)
{
    short i;
    char found;

    if (key == 8) {
        if (dat_0e1cba > 0)
            dat_0e1cba--;
        dat_0e1558[dat_0e1cba] = 0;
        dat_0b2f2c = 1;
        return;
    }
    if (key < 0x100)
        key = tolower(key);
    if (key < 'a' || key > 'z')
        return;
    if ((unsigned)dat_0e1cba >= 8)
        return;
    if (dat_0e1cba == 0)
        key = toupper(key);
    dat_0e1558[dat_0e1cba++] = key;
    dat_0e1558[dat_0e1cba] = 0;
    found = 0;
    for (i = 0; i < 0x84; i++) {
        if (str_prefix_match(system_display_name(i), dat_0e1558)) {
            found = 1;
            break;
        }
    }
    if (found) {
        dat_0b2f2c = 1;
        return;
    }
    dat_0e1cba--;
    dat_0e1558[dat_0e1cba] = found;
}

void galaxy_map_handle_event(struct gm_event *ev)
{
    int i, bestd, best, cost;
    short t;

    dat_0e1cbc = mouse_get_state(&dat_0e1cc0, &dat_0e1cbe);
    switch (ev->type) {
    case 0x80:
        galaxy_map_open();
        return;
    case 0x100:
        galaxy_map_close();
        return;
    case 1:
        galaxy_map_filter_key(ev->key);
        return;
    case 0x400:
        if (ev->key == 1)
            galaxy_map_update();
        return;
    case 2:
    case 8:
        best = -1;
        bestd = 0x424;
        for (i = 0; i < 0x84; i++) {
            if (!system_test_flag(i, 1)
                && sub_015ae0(*(struct point *)&ev->x, dat_0e1568[i].x - 5, dat_0e1568[i].y - 5,
                              dat_0e1568[i].x + 5, dat_0e1568[i].y + 5)
                && ev->y < bestd) {
                bestd = ev->y;
                best = i;
            }
        }
        if ((short)best != -1 && dat_0b2f30 == -1) {
            if (get_ticks() - dat_0b30b0 > 100) {
                dat_0b2f30 = best;
                dat_0b2f2c = 1;
            }
        } else if ((short)best != dat_0b2f30) {
            dat_0b2f30 = best;
            dat_0b2f2c = 1;
        }
        if ((short)best == -1)
            dat_0b30b0 = get_ticks();
        return;
    case 4:
        switch (ev->key) {
        case 2:
            if (dat_0b2f32) {
                dat_0b2f32 = 0;
                set_cursor_arrow();
                dat_0b2f2c = 1;
            }
            return;
        case 1:
            if (sub_015ae0(*(struct point *)&ev->x, 0x25A, 0x28, 0x27C, 0x2D)) {
                dat_0b2f3c = (dat_0e1cc0 - 0x25A) * 360 / 34;
                galaxy_project_stars();
                dat_0b2f2c = 1;
                return;
            }
            if (ev->x >= 0x256)
                return;
            if (!dat_0b2f32) {
                dat_0b2f32 = 1;
                hide_mouse_cursor();
                dat_0b2f2c = 1;
                return;
            }
            if (dat_0b2f30 < 0)
                return;
            dat_0b2f32 = 0;
            set_cursor_arrow();
            cost = system_distance(current_system, dat_0b2f30) * 40;
            if (cost >= resource_pool_get())
                return;
            t = dat_0b2f30;
            if (fleet_enter_system(0, t)) {
                if (t != current_system)
                    play_sfx(0xF11, 1, 0);
                resource_pool_spend(cost);
                current_system = t;
                orbit_planet = -1;
                system_set_flag(t, 2, 1);
                interface_set_mode(2);
            }
            dat_0b2f30 = -1;
            return;
        }
        return;
    case 0x4000:
        if (ev->key == 0x20) {
            free(dat_0e1564);
            free(dat_0e1560);
            dat_0e1564 = fleet_tally_ships();
            dat_0e1560 = galaxy_stats_build();
            dat_0b2f2c = 1;
        }
        return;
    case 0x2000:
        if (ev->key == 3) {
            switch (ev->id) {
            case 0:
            case 6:
                return;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                dat_0b2f2c = 1;
                return;
            case 7:
                interface_set_mode(2);
                return;
            case 8:
                interface_set_mode(ev->key);
                return;
            case 9:
                interface_set_mode(4);
                return;
            case 10:
                interface_set_mode(6);
                return;
            }
        }
        return;
    case 0x10:
    case 0x20:
        break;
    }
}
