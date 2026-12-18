/* The GUI engine, drafts: gui_draw_deferred (0x23630), gui_draw_tooltip (0x23680).
   Tried (wave 3, 24.11): gui_draw_tooltip 42 -> 20 by the x2 clamp through the switch index
   (`i = x2 - 0x27F; x2 = 0x27F; x1 -= i;`; the y clamp stays one expression). Left: the
   original keeps the index in edx, a dead copy in edi and i*30 in ebp before the jump table
   (ours: index in ebp). Tried: separate copy local, `(int)` switch, the global in the cases,
   x1 as the index variable, `x1 = i` before the switch (19, unnatural), four other clamp
   forms, permute.py 8 rounds - no gain. 30.11 (still 20): `if ((i = ...) != -1)`, unsigned
   i, no `case 0`, a default case, `(unsigned)`/`& 0xFF` switch, an unsigned char/int/unsigned
   local for the kind, x1/x2/y1/y2 as the index variable (x1: 20, others 52).
   gui_draw_deferred: its code matches; the differing lines are gui_draw_tooltip's jump table,
   which wcc386 puts after it in this file (the original has none there). */
#include "../sprite.h"

extern char gui_draw_enabled;                 /* drawing of new widgets allowed */
extern struct sprite dat_0e5710;        /* the screen under a tooltip */
extern int cursor_h;

void gui_groups_reset(void);
void gui_group_redraw(void);
void widget1_reset(void);
void widget2_reset(void);
void widget3_reset(void);
void widget4_reset(void);
void widget5_reset(void);
void widget6_reset(void);
void widget1_draw_all(void);
void widget2_draw_all(void);
void widget3_draw_all(void);
void widget4_draw_all(void);
void widget5_draw_all(void);
void draw_begin(void);
void draw_end(void);
void set_draw_origin(short x, short y);
void widget6_draw_all(void);
int get_ticks(void);
void *load_font(int n);
int text_width(unsigned char *s);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
void set_text_pos(int x, int y);
void set_text_colors(int fg, int bg);
void draw_text(unsigned char *s);

#pragma pack(1)
struct point {
    short x, y;
};
#pragma pack()

extern int dat_0b3338, dat_0b333c;      /* the widget under the mouse, since when */
extern unsigned char dat_0b3334;        /* its kind */
extern char ui_menu2_bar[], dat_0e47b0[], dat_0e5400[], dat_0e3748[], dat_0e2820[], dat_0e56f8[];

void gui_draw_deferred(void)
{
    set_draw_origin(0, 0);
    if (dat_0e5710.used) {
        draw_sprite(&dat_0e5710);
        sprite_free(&dat_0e5710);
    }
}

void gui_draw_tooltip(struct point m)
{
    char *tip;
    int i;
    int x1;
    int y1;
    int y2;
    int x2;

    widget6_draw_all();
    tip = 0;
    i = dat_0b3338;
    if (i != -1) {
        switch (dat_0b3334) {
        case 0:
            break;
        case 1:
            tip = *(char **)(ui_menu2_bar + i * 0x1E + 0x12);
            break;
        case 2:
            tip = *(char **)(dat_0e47b0 + i * 0x1E + 0x12);
            break;
        case 3:
            tip = *(char **)(dat_0e5400 + i * 0x26 + 0x22);
            break;
        case 4:
            tip = *(char **)(dat_0e3748 + i * 0x2A + 0x26);
            break;
        case 5:
            tip = *(char **)(dat_0e2820 + i * 0x22 + 0x1E);
            break;
        case 6:
            tip = *(char **)(dat_0e56f8 + i * 0x16 + 0x12);
            break;
        }
    }
    if (tip && *tip && get_ticks() - dat_0b333c > 1000) {
        load_font(5);
        x1 = m.x - text_width(tip) / 2 + 4;
        x2 = text_width(tip) + x1 + 4;
        y1 = m.y + 0x14;
        y2 = cursor_h + y1 + 3;
        if (x1 < 0) {
            x2 -= x1;
            x1 = 0;
        }
        if (x2 > 0x27F) {
            i = x2 - 0x27F;
            x2 = 0x27F;
            x1 -= i;
        }
        if (y1 < 0) {
            y2 -= y1;
            y1 = 0;
        }
        if (y2 > 0x1DF) {
            y1 -= y2 - 0x1DF;
            y2 = 0x1DF;
        }
        draw_begin();
        set_draw_origin(0, 0);
        capture_rect(&dat_0e5710, x1, y1, x2, y2);
        set_color(0xE);
        fill_rect(2, x1 + 1, y1 + 1, x2 - 1, y2 - 1);
        set_color(0);
        fill_rect(1, x1, y1, x2, y2);
        set_text_pos(x1 + 2, y1 + 3);
        set_text_colors(0, 0xE);
        draw_text(tip);
        draw_end();
    }
}
