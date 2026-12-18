/* GUI widgets of kind 6 (the clock), SC3.EXE 0x24FA0-0x2503F: the flags and the field +0x12 of
   the clock widget, by index and by index in a group. */
#pragma pack(1)
struct widget6 {                        /* 0x16 bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    unsigned short flags;               /* +0x10 */
    int f12;                            /* +0x12 */
};
struct gui_group {                      /* 0x4C bytes */
    char pad[0x24];
    int w6_base;                        /* +0x24 */
    char pad28[0x24];
};
#pragma pack()

extern struct widget6 dat_0e56f8[1];
extern int dat_0b3358;
extern int gui_group_depth;
extern struct gui_group gui_groups[];

void widget6_set_flags(int n, unsigned short f, char on);
char widget6_test_flags(int n, unsigned short f);
void widget6_set_f12(int n, int v);

void widget6_set_flags_group(int g, int n, unsigned short f, char on)
{
    widget6_set_flags((gui_group_depth ? gui_groups[g].w6_base : 0) + n, f, on);
}

char widget6_test_flags_group(int g, int n, unsigned short f)
{
    return widget6_test_flags((gui_group_depth ? gui_groups[g].w6_base : 0) + n, f);
}

void widget6_set_f12_group(int g, int n, int v)
{
    widget6_set_f12((gui_group_depth ? gui_groups[g].w6_base : 0) + n, v);
}

void widget6_set_f12(int n, int v)
{
    if (n >= 0 && n < dat_0b3358)
        dat_0e56f8[n].f12 = v;
}
