/* The orbit view, SC3.EXE 0x1C230-0x1C29F: the cargo scroll bar. */
#include "orbview.h"

void orbit_view_apply_cargo_scroll(void)
{
    int v;

    v = slider_get_value(0) > 0 ? slider_get_value(0) : 0;
    if (v != orbit_cargo_scroll) {
        orbit_cargo_scroll = v;
        orbit_view_scroll_cargo();
    }
}

void orbit_view_set_cargo_offset(short n)
{
    if (n != orbit_cargo_max) {
        orbit_cargo_max = n;
        slider_set_max(0, n);
        orbit_view_apply_cargo_scroll();
    }
}
