/* The orbit view, SC3.EXE 0x1B490-0x1B8CF: orbit_view_build_widgets. One int index `j` serves
   the three lists (with several definitions it is no induction variable; only the top row gets
   one), the dig-site widget stores x2 before y2. */
#include "orbview.h"

int orbit_view_build_widgets(void)
{
    struct colony *c;
    short d;
    struct digsite *ds;
    struct widget2 *w;
    signed char o;
    struct object *obj;
    unsigned pic;
    unsigned n;
    int r, k;
    int y;
    int j;

    c = colony_find(orbit_planet);
    d = digsite_find_by_planet(orbit_planet);
    ds = digsite_get(d);
    widget1_add_n(dat_0b0db4, 5);
    widget2_add_n(dat_0b0e4c, 0x44);
    widget2_add_n(dat_0b1644, 3);
    widget3_add_n(dat_0b16a0, 1);
    widget4_add_n(dat_0b16c8, 0x11);
    widget1_set_flags(0, 2, !system_is_navigable());
    widget1_set_flags(3, 2, !colony_is_player_active());
    slider_set_max(0, orbit_cargo_max);
    for (n = 0; n < 0x44; n++) {
        if ((int)n < 3) {
            j = n;
            o = orbit_top_items[j];
            obj = object_get(o);
            pic = obj->pic;
        } else if ((int)n < 0x11) {
            j = n - 3;
            o = orbit_cargo_items[j];
            obj = object_get(o);
            pic = obj->pic;
        } else if ((int)n < 0x22) {
            j = n - 0x11;
            o = orbit_crew_items[j];
            obj = object_get(o);
            pic = obj->pic;
        } else if ((int)n < 0x46) {
            k = n - 0x22;
            r = k / 17;
            k = k % 17;
            o = orbit_slot_object[r][k];
            obj = object_get(o);
            pic = orbit_object_count(orbit_slot_fleet[r][k], o);
        }
        if (o == (signed char)-1) {
            widget2_set_flags(n, 2, 1);
            widget2_set_tip(n, 0);
            widget2_set_picture(n, -1);
        } else {
            widget2_set_flags(n, 2, 0);
            widget2_set_tip(n, obj->tip);
            widget2_set_picture(n, pic);
        }
    }
    n = 0x44;
    if (c != 0) {
        w = widget2_ptr_checked(n);
        widget2_set_picture(n, race_colony_icon(c->race));
        w->x1 = MIN(MAX(c->x - 0x11, 0), 0x232);
        w->y1 = MIN(MAX(c->y - 0x11, 0xF0), 0x1BD);
        w->x2 = w->x1 + 0x23;
        w->y2 = w->y1 + 0x23;
        widget2_set_flags(n, 1, 0);
        widget2_set_flags(n, 2, c->side != 0);
        widget2_set_tip(n, orbit_colony_tip);
    } else
        widget2_set_flags(n, 1, 1);
    n++;
    if (ds != 0 && !(ds->flags & 1)) {
        ds->x = MIN(MAX(ds->x, 0x11), 0x244);
        ds->y = MIN(MAX(ds->y, 0x101), 0x1CF);
        if (digsite_test_flag(d, 2)) {
            w = widget2_ptr_checked(n);
            widget2_set_flags(n, 1, 0);
            widget2_set_flags(n, 2, 0);
            widget2_set_tip(n, orbit_dig_tip);
            w->x1 = ds->x - 0x11;
            y = ds->y;
            w->y1 = y - 0x11;
            w->x2 = w->x1 + 0x23;
            w->y2 = y + 0x12;
        }
    }
    widget2_set_flags(0x46, 1, orbit_planet == -1);
    orbit_text_ctx = push_text_context(3, 0xB4, 0x255, 0xE7);
    set_text_context(orbit_text_ctx, 1, 0xF, 0);
    return text_context_select(orbit_text_ctx);
}
