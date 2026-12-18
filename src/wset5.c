/* GUI widgets of kind 5 (labels), SC3.EXE 0x24DD0-0x24F5F: the text, the flags, the colours and
   the field +0x1E of a label, by index and by index in a group (the group variants fall through
   into the plain ones). label_set_bg compares the new value with the colour (+0x16) and stores it
   at +0x1A, as in the original. */
#pragma pack(1)
struct widget5 {                        /* 0x22 bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    char *text;                         /* +0x10 */
    unsigned short flags;               /* +0x14 */
    int color;                          /* +0x16 */
    int bg;                             /* +0x1A */
    int f1e;                            /* +0x1E */
};
struct gui_group {                      /* 0x4C bytes */
    char pad[0x20];
    int w5_base;                        /* +0x20 */
    char pad24[0x28];
};
#pragma pack()

extern struct widget5 dat_0e2820[100];
extern int dat_0b3354;
extern int gui_group_depth;
extern struct gui_group gui_groups[];

void widget5_draw_one(int n);
void widget5_set_flags(int n, unsigned short f, char on);
char widget5_test_flags(int n, unsigned short f);
void label_set_text(int n, char *s);
void label_set_color(int n, int c);
void label_set_bg(int n, int c);
void label_set_f1e(int n, int v);

void label_set_text_group(int g, int n, char *s)
{
    label_set_text((gui_group_depth ? gui_groups[g].w5_base : 0) + n, s);
}

void label_set_text(int n, char *s)
{
    if (n >= 0 && n < dat_0b3354 && s != dat_0e2820[n].text) {
        dat_0e2820[n].text = s;
        widget5_draw_one(n);
    }
}

void widget5_set_flags_group(int g, int n, unsigned short f, char on)
{
    widget5_set_flags((gui_group_depth ? gui_groups[g].w5_base : 0) + n, f, on);
}

char widget5_test_flags_group(int g, int n, unsigned short f)
{
    return widget5_test_flags((gui_group_depth ? gui_groups[g].w5_base : 0) + n, f);
}

void label_set_color_group(int g, int n, int c)
{
    label_set_color((gui_group_depth ? gui_groups[g].w5_base : 0) + n, c);
}

void label_set_color(int n, int c)
{
    if (n >= 0 && n < dat_0b3354 && c != dat_0e2820[n].color) {
        dat_0e2820[n].color = c;
        widget5_draw_one(n);
    }
}

void label_set_bg_group(int g, int n, int c)
{
    label_set_bg((gui_group_depth ? gui_groups[g].w5_base : 0) + n, c);
}

void label_set_bg(int n, int c)
{
    if (n >= 0 && n < dat_0b3354 && c != dat_0e2820[n].color) {
        dat_0e2820[n].bg = c;
        widget5_draw_one(n);
    }
}

void label_set_f1e_group(int g, int n, int v)
{
    label_set_f1e((gui_group_depth ? gui_groups[g].w5_base : 0) + n, v);
}

void label_set_f1e(int n, int v)
{
    if (n >= 0 && n < dat_0b3354)
        dat_0e2820[n].f1e = v;
}
