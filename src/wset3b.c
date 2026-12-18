/* GUI widgets of kind 3 (sliders), SC3.EXE 0x246D0-0x246FF: the minimum of a slider. */
#include "wset3.h"

int slider_get_min_group(int g, int n)
{
    return slider_get_min((gui_group_depth ? gui_groups[g].w3_base : 0) + n);
}

int slider_get_min(int n)
{
    return dat_0e5400[n].min;
}
