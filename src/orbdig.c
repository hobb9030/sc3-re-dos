/* SC3.EXE 0x1D1B0-0x1D30F: orbit_open_create_dig. */
#include "orbitdlg.h"

struct ev {
    unsigned type;
    int key;
    int n;                          /* +0x08: the widget */
    struct point p;                 /* +0x0C */
};

extern short orbit_crew_items[17];
extern struct gui_group dat_0b2568;
extern struct w2rec dat_0b25b4[3];
extern struct w3rec dat_0b2610[1];
extern struct w5rec dat_0b2638[3];

signed char res_of_object(signed char k);
void orbit_clear_crew_highlight(void);

void orbit_open_create_dig(struct ev *e)
{
    signed char id;
    signed char k;
    struct digsite *ds;
    struct object *o;
    signed char ob;
    int value;
    int count;
    int i;

    i = e->n - 0x11;
    id = orbit_crew_items[i];
    k = res_of_object(id);
    ds = digsite_get(digsite_find_by_planet(orbit_planet));
    o = object_get(0x1E);
    dat_0b25b4[0].tip = o->tip;
    dat_0b25b4[0].pic = o->pic;
    ob = object_of_kind(k);
    o = object_get(ob);
    count = o->count;
    if (count != 0) {
        orbit_clear_crew_highlight();
        dat_0b25b4[1].tip = o->tip;
        dat_0b25b4[1].pic = o->pic;
        dat_0b2638[0].value = &o->count;
        dat_0b25b4[2].tip = orbit_dig_tip;
        dat_0b25b4[2].pic = race_digsite_icon(k);
        dat_0b2638[2].value = &ds->crew;
        o = object_get(ob);
        o->count--;
        value = ++ds->crew;
        count = o->count;
        dat_0b2610[0].min = 1;
        dat_0b2610[0].value = value;
        value += count;
        if (digsite_rate_max() < value)
            value = digsite_rate_max();
        dat_0b2610[0].max = value;
        gui_group_push(&dat_0b2568, e->p);
        widget2_add_n(dat_0b25b4, 3);
        widget3_add_n(dat_0b2610, 1);
        widget5_add_n(dat_0b2638, 3);
        orbit_dialog = 9;
    } else
        widget2_set_flags(e->n, 4, 0);
    gui_draw_all();
    orbit_selected = e->n;
}
