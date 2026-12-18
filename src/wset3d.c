/* GUI widgets of kind 3 (sliders), SC3.EXE 0x248A0-0x2496F: the maximum, the flags and the label
   of a slider, by index and by index in a group. */
#include "wset3.h"

int slider_get_max_group(int g, int n)
{
    return slider_get_max((gui_group_depth ? gui_groups[g].w3_base : 0) + n);
}

int slider_get_max(int n)
{
    return dat_0e5400[n].max;
}

void widget3_set_flags_group(int g, int n, unsigned short f, char on)
{
    widget3_set_flags((gui_group_depth ? gui_groups[g].w3_base : 0) + n, f, on);
}

char widget3_test_flags_group(int g, int n, unsigned short f)
{
    return widget3_test_flags((gui_group_depth ? gui_groups[g].w3_base : 0) + n, f);
}

void slider_set_label_group(int g, int n, char *s)
{
    slider_set_label((gui_group_depth ? gui_groups[g].w3_base : 0) + n, s);
}

void slider_set_label(int n, char *s)
{
    if (n >= 0 && n < dat_0b334c)
        dat_0e5400[n].label = s;
}
