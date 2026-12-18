/* The orbit view, SC3.EXE 0x1CA50-0x1CA8F: a click on the transfer buttons. */
#include "orbitdlg.h"

struct ev {
    unsigned type;
    int key;
    int n;                          /* +0x08: the widget */
    struct point p;                 /* +0x0C */
};

void orbit_open_ru_transfer(struct point p);
void orbit_close_transfer(struct point p);
void orbit_open_crew_transfer(struct point p);

void orbit_transfer_click(struct ev *e)
{
    switch (e->n) {
    case 0:
        orbit_open_ru_transfer(e->p);
        break;
    case 1:
        orbit_close_transfer(e->p);
        break;
    case 2:
        orbit_open_crew_transfer(e->p);
        break;
    }
}
