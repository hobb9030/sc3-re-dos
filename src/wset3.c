/* GUI widgets of kind 3 (sliders), SC3.EXE 0x24590-0x2460F: the visible part of the range set and
   read, by index and by index in a group (the group variants fall through into the plain ones). */
#include "wset3.h"

void slider_set_step_group(int g, int n, int v)
{
    slider_set_step((gui_group_depth ? gui_groups[g].w3_base : 0) + n, v);
}

void slider_set_step(int n, int v)
{
    if (n >= 0 && n < dat_0b334c && v != dat_0e5400[n].step) {
        dat_0e5400[n].step = v;
        widget3_draw_one(n);
    }
}

int slider_get_step_group(int g, int n)
{
    return slider_get_step((gui_group_depth ? gui_groups[g].w3_base : 0) + n);
}

int slider_get_step(int n)
{
    return dat_0e5400[n].step;
}
