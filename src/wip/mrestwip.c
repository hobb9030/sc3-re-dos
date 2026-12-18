/* The HyperMelee menu, SC3.EXE 0x330B0-0x335AF: melee_restart_confirm_dialog - "Restart Game?"
   in a box with the buttons Cancel and OK. Only Cancel is counted in ui_button_count: OK sits
   at index ui_button_count. Enter presses the highlighted button (OK at first), Esc OK, C
   Cancel, left and right move the highlight. The box is erased to the starfield afterwards; the
   result is true for OK.
   Rewrite round 2 (24.11): 185 -> 2 lines (--exact). Keys: fill_rect is called without a
   prototype in the original (the box corners are unsigned short and reach it zero-extended:
   `xor edx, edx; mov dx, [esp+0x58]`); `mx = ev.x; my = ev.y;` copied into locals before the
   click loop (they take esi/edi, so cur/prev/sel stay in memory as in the original);
   `switch (ev.type)`; case 0x14D before 0x14B (block order); `hi` stored before `lo`;
   `tooltip_hover = tooltip_shown = -1`, `cur = prev = ui_button_count`, `prev = cur = sel`
   (the inner assignment is stored first); y2 assigned with x1/y1/x2 at the top; `unsigned short`
   x, i, mx, my (declared `i, my, mx`).
   Left: `xor ebx, ebx` (zero-extending x) is placed before `add eax, 0xd1` instead of after it.
   Tried: x = x1 + ..., x2 - x1 - w, a separate `w`, casts, int x with (unsigned short) uses,
   every position of the x declaration, ev/buf order - no gain; permute.py 8 rounds - no gain.
   Tried (wave 4, 24.11): x from x1/x2 (`(x2 - x1 - w) / 2 + x1`, folded to the same code),
   `0xD1 + ...`, `(unsigned short)(...)`, x as int/unsigned with a cast or `& 0xFFFF`, a
   separate half-width local, `(short)` on the difference - the xor stays before the add.
   MATCHES (near round, 24.11): an unused label right after `x = ...` (a block boundary, W118)
   keeps the zero-extension after the add; then the corners declared `x1, y2, x2, y1` in one
   declaration (all 24 orders tried, split and joined; the rest by search.py --climb). 
   It matches (24.11) but cannot leave src/wip alone: after its code and the compiler's padding
   the jump table of melee_device_setup_dialogs starts at 0x33570, so both were one object -
   move it together with that function (build: "reference to 33570 inside the replaced module"). */
#pragma pack(1)
struct ui_widget {                  /* 0x1D bytes */
    int x, y, h, w;                 /* +0x00 */
    char enabled;                   /* +0x10 */
    signed char color;              /* +0x11 */
    signed char hi, lo;             /* +0x12 */
    char f14;
    char *label;                    /* +0x15 */
    char *tooltip;                  /* +0x19 */
};
struct ev {
    unsigned type;                  /* 1 key, 4 click */
    unsigned key;
    int f8;
    unsigned short x, y;            /* +0x0C */
    int f10;
};
#pragma pack()

extern struct ui_widget ui_button_bar[];
extern int ui_button_count;
extern short tooltip_hover, tooltip_shown;
extern char dat_0a8e1c[];           /* "Restart Game?" */
extern char dat_0a8e2c[];           /* "Cancel" */
extern char dat_0a8e34[];           /* "OK" */

void ui_tooltip_erase(void);
void draw_begin(void);
void draw_end(void);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);   /* no prototype in the original */
int move_to(short x, short y);
int line_to(short x, short y);
void *load_font(int n);
int sprintf(char *buf, char *fmt, ...);
int text_width(char *s);
void set_text_pos(int x, int y);
void set_text_colors(int fg, int bg);
void draw_text(char *s);
void ui_widget_draw(short i, short color);
void key_flush(void);
int ui_get_event(int mask, struct ev *e);
void ui_widget_highlight(short i, short old);
char ui_widget_run_button(short n, char *label, char use_mouse);
void set_clip_rect(short x1, short y1, short x2, short y2);
void melee_draw_starfield(short zoom);
void reset_clip_rect(void);

char melee_restart_confirm_dialog(void)
{
    char buf[60];
    unsigned short x1, y2, x2, y1;
    unsigned short x;
    short cur;
    short prev;
    struct ev ev;
    short sel;
    unsigned short i;
    unsigned short my;
    unsigned short mx;
    char ok;

    ui_tooltip_erase();
    x1 = 0xD1;
    y1 = 0xA0;
    x2 = 0x1A7;
    y2 = 0xD2;
    tooltip_hover = tooltip_shown = -1;
    draw_begin();
    set_color(7);
    fill_rect(2, 0xD2, 0xA1, 0x1A6, 0xD1);
    move_to(0xD1, 0xD2);
    set_color(8);
    line_to(0x1A7, 0xD2);
    line_to(0x1A7, 0xA0);
    set_color(0xF);
    line_to(0xD1, 0xA0);
    line_to(0xD1, 0xD2);
    load_font(1);
    sprintf(buf, dat_0a8e1c);
    x = (0xD6 - text_width(buf)) / 2 + 0xD1;
block:      /* unused: a block boundary, keeps `xor ebx, ebx` after the add */
    set_text_pos(x + 1, 0xA8);
    set_text_colors(0xD5, -1);
    draw_text(buf);
    set_text_pos(x, 0xA7);
    set_text_colors(0x1E, -1);
    draw_text(buf);
    ui_button_bar[ui_button_count].x = 0xD3;
    ui_button_bar[ui_button_count].y = 0xC0;
    ui_button_bar[ui_button_count].w = 0x66;
    ui_button_bar[ui_button_count].h = 0x10;
    ui_button_bar[ui_button_count].label = dat_0a8e2c;
    ui_button_bar[ui_button_count].color = 7;
    ui_button_bar[ui_button_count].hi = 0xF;
    ui_button_bar[ui_button_count].lo = 8;
    ui_button_bar[ui_button_count].enabled = 1;
    ui_widget_draw(ui_button_count++, 0x1E);
    ui_button_bar[ui_button_count].x = 0x13E;
    ui_button_bar[ui_button_count].y = 0xC0;
    ui_button_bar[ui_button_count].w = 0x66;
    ui_button_bar[ui_button_count].h = 0x10;
    ui_button_bar[ui_button_count].label = dat_0a8e34;
    ui_button_bar[ui_button_count].color = 7;
    ui_button_bar[ui_button_count].hi = 0xF;
    ui_button_bar[ui_button_count].lo = 8;
    ui_button_bar[ui_button_count].enabled = 1;
    ui_widget_draw(ui_button_count, 0xC);
    draw_end();
    key_flush();
    cur = prev = ui_button_count;
    do {
        sel = -1;
        ui_get_event(0x7FFF, &ev);
        switch (ev.type) {
        case 1:
            switch (ev.key) {
            case 0xD:
                sel = cur;
                break;
            case 0x1B:
                sel = ui_button_count;
                break;
            case 'C':
            case 'c':
                sel = ui_button_count - 1;
                break;
            case 0x14D:
                if (cur++ > ui_button_count)
                    cur = ui_button_count - 1;
                break;
            case 0x14B:
                if (cur-- < ui_button_count - 1)
                    cur = ui_button_count;
                break;
            }
            break;
        case 4:
            mx = ev.x;
            my = ev.y;
            for (i = ui_button_count - 1; i <= ui_button_count; i++)
                if (mx >= ui_button_bar[i].x && mx <= ui_button_bar[i].x + ui_button_bar[i].w &&
                    my >= ui_button_bar[i].y && my <= ui_button_bar[i].y + ui_button_bar[i].h) {
                    sel = i;
                    break;
                }
            break;
        }
        if (sel >= 0) {
            ui_widget_highlight(sel, prev);
            prev = cur = sel;
            if (!ui_widget_run_button(sel, 0, ev.type == 4))
                sel = -1;
        } else if (cur != prev) {
            ui_tooltip_erase();
            ui_widget_highlight(cur, prev);
            prev = cur;
        }
    } while (sel < ui_button_count - 1);
    ok = sel == ui_button_count;
    ui_button_count--;
    draw_begin();
    set_color(0);
    fill_rect(2, x1, y1, x2, y2);
    set_clip_rect(0, 0, 0x255, 0x1DF);
    melee_draw_starfield(0x19);
    reset_clip_rect();
    draw_end();
    return ok;
}
