/* GUI widgets of kind 3 (sliders), SC3.EXE 0x247A0-0x247CF: the value of a slider. */
#include "wset3.h"

int slider_get_value_group(int g, int n)
{
    return slider_get_value((gui_group_depth ? gui_groups[g].w3_base : 0) + n);
}

int slider_get_value(int n)
{
    return dat_0e5400[n].value;
}
