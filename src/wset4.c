/* GUI widgets of kind 4 (bars), SC3.EXE 0x24A70-0x24A9F: the minimum of a bar. */
#include "wset4.h"

int bar_get_min_group(int g, int n)
{
    return bar_get_min((gui_group_depth ? gui_groups[g].w4_base : 0) + n);
}

int bar_get_min(int n)
{
    return dat_0e3748[n].min;
}
