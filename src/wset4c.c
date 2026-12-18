/* GUI widgets of kind 4 (bars), SC3.EXE 0x24C30-0x24DCF: the maximum, the flags, the colours of
   the full and the empty part, the field +0x26 and the record of a bar, by index and by index in
   a group (the group variants fall through into the plain ones). */
#include "wset4.h"

int bar_get_max_group(int g, int n)
{
    return bar_get_max((gui_group_depth ? gui_groups[g].w4_base : 0) + n);
}

int bar_get_max(int n)
{
    return dat_0e3748[n].max;
}

void widget4_set_flags_group(int g, int n, unsigned short f, char on)
{
    widget4_set_flags((gui_group_depth ? gui_groups[g].w4_base : 0) + n, f, on);
}

char widget4_test_flags_group(int g, int n, unsigned short f)
{
    return widget4_test_flags((gui_group_depth ? gui_groups[g].w4_base : 0) + n, f);
}

void bar_set_color_full_group(int g, int n, int c)
{
    bar_set_color_full((gui_group_depth ? gui_groups[g].w4_base : 0) + n, c);
}

void bar_set_color_full(int n, int c)
{
    if (n >= 0 && n < dat_0b3350 && c != dat_0e3748[n].color_full) {
        dat_0e3748[n].color_full = c;
        widget4_draw_one(n);
    }
}

void bar_set_color_empty_group(int g, int n, int c)
{
    bar_set_color_empty((gui_group_depth ? gui_groups[g].w4_base : 0) + n, c);
}

void bar_set_color_empty(int n, int c)
{
    if (n >= 0 && n < dat_0b3350 && c != dat_0e3748[n].color_empty) {
        dat_0e3748[n].color_empty = c;
        widget4_draw_one(n);
    }
}

void bar_set_f26_group(int g, int n, int v)
{
    bar_set_f26((gui_group_depth ? gui_groups[g].w4_base : 0) + n, v);
}

void bar_set_f26(int n, int v)
{
    if (n >= 0 && n < dat_0b3350)
        dat_0e3748[n].f26 = v;
}

struct widget4 *widget4_ptr_group(int g, int n)
{
    return widget4_ptr_n((gui_group_depth ? gui_groups[g].w4_base : 0) + n);
}

struct widget4 *widget4_ptr_n(int n)
{
    return &dat_0e3748[n];
}
