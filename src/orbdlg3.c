/* The orbit view, SC3.EXE 0x1CE60-0x1CF3F: a click on a crew slot - a crew transfer, or with a
   marker on the surface a new dig site (next to an unexplored one) or a new colony. */
#include <stdlib.h>
#include "orbitdlg.h"

struct ev {
    unsigned type;
    int key;
    int n;                          /* +0x08: the widget */
    struct point p;                 /* +0x0C */
};

extern short orbit_marker_x, orbit_marker_y;

void play_sfx(unsigned short sfx, int a, int b);
void orbit_open_crew_transfer_race(struct ev *e);
void orbit_open_create_colony(struct ev *e);
void orbit_open_create_dig(struct ev *e);

void orbit_action_click(struct ev *e)
{
    short d;
    struct digsite *ds;
    char colony;

    if (orbit_marker_x != 0 || orbit_marker_y != 0) {
        d = digsite_find_by_planet(orbit_planet);
        ds = digsite_get(d);
        colony = 1;
        if (ds != 0 && abs(ds->x - orbit_marker_x) < 0x20 && abs(ds->y - orbit_marker_y) < 0x20
            && !digsite_test_flag(d, 2) && !digsite_test_flag(d, 1))
            colony = 0;
        play_sfx(0xF18, 1, 0);
        if (colony)
            orbit_open_create_colony(e);
        else
            orbit_open_create_dig(e);
    } else
        orbit_open_crew_transfer_race(e);
}
