/* GUI widgets of kind 4 (bars), SC3.EXE 0x24B40-0x24B6F: the value of a bar. */
#include "wset4.h"

int bar_get_value_group(int g, int n)
{
    return bar_get_value((gui_group_depth ? gui_groups[g].w4_base : 0) + n);
}

int bar_get_value(int n)
{
    return dat_0e3748[n].value;
}
