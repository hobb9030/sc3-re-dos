/* SC3.EXE 0x1BB70-0x1BD8F: orbit_view_scroll_cargo, orbit_view_refresh_crew_items. */
#include "orbview.h"

void orbit_view_scroll_cargo(void)
{
    short cap;
    short o;
    short n;
    struct object *obj;
    signed char id;
    int w;

    cap = object_capacity();
    for (o = 0; (unsigned)o < 14; o++)
        orbit_cargo_items[o] = -1;
    n = -orbit_cargo_scroll;
    for (o = 0; o < cap; o++) {
        obj = object_get(o);
        if (obj != 0 && obj->owner == -1 && obj->kind == 1) {
            if (n >= 0 && (unsigned)n < 14)
                orbit_cargo_items[n] = o;
            n++;
        }
    }
    orbit_view_set_cargo_offset(n + orbit_cargo_scroll);
    for (o = 0; (unsigned)o < 14; o++) {
        w = o + 3;
        id = orbit_cargo_items[o];
        if (id == (signed char)-1) {
            widget2_set_flags(w, 2, 1);
            widget2_set_tip(w, 0);
            widget2_set_picture(w, -1);
        } else {
            obj = object_get(id);
            widget2_set_flags(w, 2, 0);
            widget2_set_tip(w, obj->tip);
            widget2_set_picture(w, obj->pic);
        }
    }
}

void orbit_view_refresh_crew_items(void)
{
    short cap;
    
    int i;
    unsigned n;
    struct object *obj;
    struct race *r;
    signed char o;
    unsigned pic;

    cap = object_capacity();
    for (n = 0; n < 17; n++)
        orbit_crew_items[n] = -1;
    n = 0;
    for (i = 0; i < cap; i++) {
        obj = object_get(i);
        if (obj != 0 && obj->owner == -1) {
            r = race_get(res_of_object(i));
            if (obj->kind == 2 && r != 0 && r->f2 == 0) {
                if ((int)n >= 0 && n < 17)
                    orbit_crew_items[n] = i;
                n++;
            }
        }
    }
    n = 0;
    do {
        o = orbit_crew_items[n];
        obj = object_get(o);
        pic = obj->pic;
        if (o == (signed char)-1) {
            widget2_set_flags(n + 0x11, 2, 1);
            widget2_set_tip(n + 0x11, 0);
            widget2_set_picture(n + 0x11, -1);
        } else {
            widget2_set_flags(n + 0x11, 2, 0);
            widget2_set_tip(n + 0x11, obj->tip);
            widget2_set_picture(n + 0x11, pic);
        }
    } while (++n < 17);
}
