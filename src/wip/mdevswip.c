/* The HyperMelee device setup, SC3.EXE 0x335B0-0x36DCF: melee_device_setup_dialogs - the setup
   dialog of the input device of player p, opened by hyper_melee_screen when the device already
   chosen is pressed again. A bevelled box (its size depends on the device) is drawn over the
   menu, the dialog runs, the new setting is written to LEGEND.INI (ini_set) and the box is
   erased to the starfield. A kind outside 1-4, or a remote player without a serial link
   (link_kind 0 or 3 = network), returns at once without drawing.
   - Keyboard (kind 1): "Setup Player %d Keyboard", the five actions with their keys
     (player_key_bindings_draw), buttons Reset (ui_button_count) and OK (ui_button_count + 1,
     not counted). The action being set is sel 0-4: any new key (key_last_scan, not Esc, not
     the last one seen) is bound to it unless reserved (player_key_binding_set) and sel moves
     on; a click on an action selects it. At sel 5 (all set) Enter presses the highlighted
     button, R Reset, left and right move between the two; Esc is OK at any time. Reset puts
     back default_keys. Written as PLAYERn=KEYBOARDn with the five key names (spaces as '_').
   - Joystick (kind 2): "Calibrate Joystick %d" (1 or 2: the second when the buttons function
     is joy2_button_state). The BIOS (int 15h, AH=84h, DX=1) tells whether the stick is there;
     if not, "No Joystick Detected" and only OK. Otherwise a square with a cross, the position
     read every 100 ticks and shown as a small circle (the pixels under it saved in a sprite),
     and the prompts "Push stick to upper left corner", "lower right corner", "Joystick
     calibrated": each press of a fire button of that stick (0x30 / 0xC0) moves to the next
     prompt, the third marks joy_present. Buttons Reset (back to the first prompt,
     joystick_reset_calibration) and OK; R Reset, Enter OK, Esc Reset once calibrated (OK
     otherwise, as in the original). Written as PLAYERn=JOYSTICKn with the calibration, only if
     the stick is calibrated.
   - Mouse (kind 3): "Setup Mouse", two rows of radio buttons Relative/Absolute: Thrust
     (mouse_rel_y) and Rotation (mouse_rel_x). Up, down and Tab move between the rows, left
     and right toggle the row, a click picks a radio; only OK. Written as PLAYERn=MOUSE with R
     or A for X then Y.
   - Modem (kind 4, link_kind 2): "Setup Modem", three fields (modem_serial_settings_dialog):
     0 the baud rate (four radios 9600-28800), 1 the comm port (1-4), 2 Answer/Dial with the
     number box. Up, down and Tab move between fields, left and right change the value of the
     field, A and D pick Answer or Dial, digits and ',' type the number (dial mode, number
     field, up to 31 characters), Backspace deletes, 1-4 pick the port outside the number
     field; clicks on the radios, on the number box (= Dial). Written as PLAYERn=MODEM port
     baud A, or D with the number.
   - Cable (kind 4, link_kind 1): "Comm Port number", four radios 1-4 (keys 1-4, left,
     right, clicks); written as PLAYERn=CABLE port baud.
   The radio buttons are entered in ui_button_bar after ui_button_count as hit areas only;
   the count is raised over them while the dialog runs and lowered back afterwards.
   Oddities of the original kept here: in the joystick dialog left and right compare the
   highlight before moving it (it may go one past OK and to the button before Reset); in the
   mouse dialog the keys do not move the remembered radio `cur`, so a click on a radio that
   was chosen by keys afterwards may be ignored; in the modem dialog a click on Dial when Dial
   is already chosen is not recognised as such (the test is ui_button_count - 9 + modem_mode
   where the radio of mode m is ui_button_count - 5 - m) and a click there that does not change
   the mode still moves `field` to 2 without redrawing the field highlight; a digit is
   appended with `modem_number[strlen] = c; modem_number[strlen + 1] = 0` (the second strlen
   runs on the string whose terminator was just overwritten); Backspace works in any field
   and also in answer mode (when the number is not empty), and in dial mode on an empty number
   clears modem_number[-1] (the top byte of modem_mode); an unmatched serial_baud leaves
   `baudsel` uninitialised. The standard headers are included for the strcpy/strlen
   intrinsics (inline in the original) and int386/union REGS.
   State: draft; the logic follows the original block by block (calls, constants, strings,
   globals), not compiled to the same bytes (14434 bytes against 14368). */
#include <dos.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#pragma pack(1)
struct ui_widget {                  /* 0x1D bytes */
    int x, y, h, w;                 /* +0x00 */
    char enabled;                   /* +0x10 */
    signed char color;              /* +0x11 */
    signed char hi, lo;             /* +0x12 */
    char f14;
    char *label;                    /* +0x15 */
    unsigned tooltip;               /* +0x19 */
};
struct ev {
    unsigned type;                  /* 1 key, 2 mouse move, 4 click, 8 button release */
    unsigned key;                   /* +0x04 */
    int f8;
    unsigned short x, y;            /* +0x0C */
    int f10;
};
struct player_input {
    void *buttons;
    unsigned char kind;             /* 1-3 human, 4 remote, 5-7 computer */
};
struct player_keys {
    int rot_left, rot_right, thrust, fire, special;
};
struct sprite {                     /* 0x1E bytes (sprite_init) */
    unsigned short magic;
    int f2;
    char used;                      /* +0x06: holds pixels */
    char f7;
    void *data;
    char buf[17];
    char f1d;
};
struct text12 {
    char s[12];
};
struct text17 {
    char s[17];
};
#pragma pack()

extern struct ui_widget ui_button_bar[];
extern int ui_button_count;
extern struct player_input player_input[2];
extern struct player_keys player_keys[2];
extern int default_keys[2][5];
extern char *key_names[];
extern char joy_present[2];
extern unsigned short joy_cal[2][4];
extern char mouse_rel_x, mouse_rel_y;
extern char link_kind;
extern int modem_mode, serial_port, serial_baud;
extern char modem_number[];
extern int cursor_h, cursor_half_h;
extern char *dat_0c13ac[2];         /* "Answer", "Dial" */
extern char *dat_0c13b4[2];         /* "Relative", "Absolute" */
extern unsigned short dat_0c13bc[4];    /* 9600, 14400, 19200, 28800 */
extern char dat_0a8e34[];           /* "OK" */
extern char dat_0a8e38[];           /* "Setup Player %d Keyboard" */
extern char dat_0a8e54[];           /* "Reset" */
extern char dat_0a8e5c[];           /* "PLAYER%d=KEYBOARD%d %s %s %s %s %s\r\n" */
extern char dat_0a8e84[];           /* "Calibrate Joystick %d" */
extern char dat_0a8e9c[];           /* "No Joystick Detected" */
extern char dat_0a8eb4[];           /* "PLAYER%d=JOYSTICK%d %3d %3d %3d %3d\r\n" */
extern struct text12 dat_0a8edc;    /* "Setup Mouse" */
extern char dat_0a8ee8[];           /* "PLAYER%d=MOUSE %c %c\r\n" */
extern struct text12 dat_0a8f00;    /* "Setup Modem" */
extern char dat_0a8f0c[];           /* "PLAYER%d=MODEM %d %5d A\r\n" */
extern char dat_0a8f28[];           /* "PLAYER%d=MODEM %d %5d D%s\r\n" */
extern char dat_0a8f44[];           /* "PLAYER%d=CABLE %d %5d\r\n" */
extern struct text17 dat_0a8e08;    /* "Comm Port number" */

void joy2_button_state(void);
void draw_begin(void);
void draw_end(void);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
int move_to(short x, short y);
int line_to(short x, short y);
void *load_font(int n);
int get_ticks(void);
int text_width(char *s);
void set_text_pos(int x, int y);
void set_text_colors(int fg, int bg);
void draw_text(char *s);
void ui_widget_draw(short i, short color);
void ui_widget_highlight(short i, short old);
char ui_widget_run_button(short n, char *label, char use_mouse);
int ui_get_event(int mask, struct ev *e);
void save_screenshot_pcx(void);
void player_key_bindings_draw(unsigned short player, unsigned short sel, unsigned short x1, unsigned short y1,
                              unsigned short x2, unsigned short y2);
char player_key_binding_set(unsigned short p, int key, int which);
int key_down(int scan);
void key_flush(void);
int key_last_scan(void);
void ini_set(short at_end, char *line);
void joystick_reset_calibration(unsigned char j);
void joystick_draw_calibration_prompt(unsigned short msg, unsigned short x1, unsigned short y1, unsigned short x2,
                                      unsigned short y2);
void joystick_draw_readout_and_calibrate(unsigned char j, unsigned short x1, unsigned short y1, unsigned short x2,
                                         unsigned short y2, unsigned short *minx, unsigned short *miny,
                                         unsigned short *maxx, unsigned short *maxy, unsigned short *px,
                                         unsigned short *py);
unsigned char joy_buttons(int mask);
struct sprite sprite_init(void);
void sprite_free(struct sprite *s);
void draw_sprite(struct sprite *s);
int capture_rect(struct sprite *s, int x1, int y1, int x2, int y2);
void melee_draw_circle(int mode, int cx, int cy, int r, short fill, short color);
void melee_radio_option_draw(char *s, unsigned short x, unsigned short y, unsigned short on, unsigned short sel);  /* the callers zero-extend both */
void melee_radio_pair_redraw(char *a, char *b, unsigned short x1, unsigned short y1, unsigned short x2,
                             unsigned short y2);
void joystick_axis_setup(unsigned short mode2, unsigned short mode1, unsigned short x, unsigned short y);
void modem_serial_settings_dialog(unsigned short cur, short old, unsigned short x, unsigned short y, unsigned short x2);
void modem_draw_number_box(unsigned short x1, unsigned short y1, unsigned short x2, unsigned short y2);
void modem_draw_number_text(unsigned short x1, unsigned short y1, unsigned short x2, unsigned short y2);
void set_clip_rect(short x1, short y1, short x2, short y2);
void melee_draw_starfield(short zoom);
void reset_clip_rect(void);

/* (x, y) - the mouse position of the last click - inside button i */
#define HIT(i) (x >= ui_button_bar[i].x && x <= ui_button_bar[i].x + ui_button_bar[i].w && \
                y >= ui_button_bar[i].y && y <= ui_button_bar[i].y + ui_button_bar[i].h)
/* a 0x66 x 0x10 button at the bottom of the box */
#define BUTTON(i, bx, text) { \
    ui_button_bar[i].x = (bx); \
    ui_button_bar[i].y = y2 - 0x12; \
    ui_button_bar[i].w = 0x66; \
    ui_button_bar[i].h = 0x10; \
    ui_button_bar[i].color = 7; \
    ui_button_bar[i].hi = 0xF; \
    ui_button_bar[i].lo = 8; \
    ui_button_bar[i].enabled = 1; \
    ui_button_bar[i].label = (text); }
/* the title, centred, with its shadow */
#define TITLE_POS_FIRST() { \
    set_text_pos(x + 1, y1 + 8); \
    set_text_colors(0xD5, -1); \
    draw_text(title); \
    set_text_pos(x, y1 + 7); \
    set_text_colors(0x1E, -1); \
    draw_text(title); }
#define TITLE_COLORS_FIRST() { \
    set_text_colors(0xD5, -1); \
    set_text_pos(x + 1, y1 + 8); \
    draw_text(title); \
    set_text_colors(0x1E, -1); \
    set_text_pos(x, y1 + 7); \
    draw_text(title); }
/* the modem number box: the button before the comm port radios */
#define NUMBER_BOX(f) f(ui_button_bar[ui_button_count - 5].x, ui_button_bar[ui_button_count - 5].y, \
                        ui_button_bar[ui_button_count - 5].x + ui_button_bar[ui_button_count - 5].w, \
                        ui_button_bar[ui_button_count - 5].y + ui_button_bar[ui_button_count - 5].h)
/* the radios of the modem dialog */
#define BAUD_X(n) (((n) % 2 * 2 + 1) * q + x1 - 8)
#define BAUD_Y(n) ((n) / 2 * (cursor_h + cursor_half_h) + y1 + 0x2D)
#define BAUD_YG(n) ((n) / 2 * (cursor_h + cursor_half_h) + (y1 + 0x2D))
#define MODE_X(m) (((2 - (m) + 1) * 2 - 1) * q2 + x1 - 8)
#define PORT_X(n) (((n) * 2 - 1) * q3 + x1 - 4)
/* the radios of the mouse dialog: r = row * 2 + (0 Relative, 1 Absolute) */
#define MOUSE_X(r) (col * ((r) % 2 * 2 + 1) + x1 + 0x2D)

void melee_device_setup_dialogs(unsigned short p)
{
    unsigned short by, by2, bxl, bxr;
    unsigned state;
    char line[80], keys[5][13], title[60], title2[60], num[20];
    struct ev kev, jev, mev, dev, cev;
    struct sprite spr;
    union REGS r;
    unsigned short x, y;            /* the title x, the mouse position, the joystick cursor */
    unsigned short sel, k, i, n, m, col, q, q2, q3, field, oldf;
    unsigned short newr, oldr, prevr, old_sel, ya, yb, ty_mode, ty_port, ty;
    short old, hit, cur, prev, baudsel;
    int w, bw, half, mid, sx, sy, tick, last, mm;
    unsigned char j;
    unsigned short x2, y2, x1, y1;
    char found, first;

    state = 0;
    j = 0;
    switch (player_input[p].kind) {
    case 1:
        x1 = 0xC0;
        y1 = 0xA6;
        x2 = 0x196;
        y2 = 0x13A;
        break;
    case 2:
        x1 = 0xC0;
        y1 = 0x9A;
        x2 = 0x196;
        y2 = 0x14C;
        j = player_input[p].buttons == joy2_button_state;
        state = joy_present[j] ? 2 : 0;
        break;
    case 4:
        switch (link_kind) {
        case 1:
            x1 = 0xD1;
            y1 = 0xC6;
            x2 = 0x185;
            y2 = 0x104;
            break;
        case 2:
            x1 = 0xD1;
            y1 = 0x97;
            x2 = 0x185;
            y2 = 0x163;
            break;
        default:
            return;
        }
        break;
    case 3:
        x1 = 0xC0;
        y1 = 0xBA;
        x2 = 0x196;
        y2 = 0x112;
        break;
    default:
        return;
    }
    draw_begin();
    set_color(7);
    fill_rect(2, x1 + 1, y1 + 1, x2 - 1, y2 - 1);
    move_to(x1, y2);
    set_color(8);
    line_to(x2, y2);
    line_to(x2, y1);
    set_color(0xF);
    line_to(x1, y1);
    line_to(x1, y2);
    load_font(1);
    tick = get_ticks();
    w = x2 - x1;
    switch (player_input[p].kind) {

    case 1:                                         /* keyboard */
        /* Range keyboard (agent md_key, 24.11): 168 -> 82 not ok (total ok 2943 -> 3082, frame 0x300);
         * done: switch (kev.type) with case 0x1B first (dispatch and case order as the original),
         * if (run_button) { if (Reset) ... } else hit = -1 (block order), ui_button_count-- after the
         * loop (the original decrements hit's register), ui_button_count - 1 > --cur (cmp operands);
         * outside the range: short old, hit, cur, prev, baudsel (was hit, cur, prev, old, baudsel) -
         * register ties, fixes the allocation of the click-on-a-row test (x spilled, y1 + 0xE in esi).
         * left: ui_widget_draw(ui_button_count++) count in edx instead of eax (14), sel++ reloaded for
         * the call (12), hit in esi instead of ebx (6), y1 + 0xE + cursor_h + cursor_half_h kept in
         * esi instead of a slot (14), sel = 0 in ecx instead of ebx - register choices. */
        sprintf(title, dat_0a8e38, p + 1);
        x = (w - text_width(title)) / 2 + x1;
        TITLE_POS_FIRST();
        bw = w - 0xCC;
        BUTTON(ui_button_count, x1 + bw / 4, dat_0a8e54);
        ui_widget_draw(ui_button_count++, 0x1E);
        BUTTON(ui_button_count, x1 + 0x66 + bw * 3 / 4, dat_0a8e34);
        sel = 0;
        ui_widget_draw(ui_button_count, 0xC);
        player_key_bindings_draw(p, 0, x1, y1, x2, y2);
        draw_end();
        while (key_down(0x1C)) {
            draw_begin();
            draw_end();
        }
        key_flush();
        last = key_last_scan();
        cur = prev = ui_button_count;
        do {
            hit = -1;
            ui_get_event(0x7FFF, &kev);
            switch (kev.type) {
            case 1:
                switch (kev.key) {
                case 0x1B:
                    hit = ui_button_count;
                    break;
                case 0xD:
                    if (sel == 5) {
                        hit = cur;
                        last = key_last_scan();
                        while (key_down(kev.key))
                            ;
                    }
                    break;
                case 'R':
                case 'r':
                    if (sel == 5) {
                        hit = ui_button_count - 1;
                        last = key_last_scan();
                        while (key_down(kev.key))
                            ;
                    }
                    break;
                case 0x14B:
                    if (sel == 5) {
                        if (ui_button_count - 1 > --cur)
                            cur = ui_button_count;
                    }
                    break;
                case 0x14D:
                    if (sel == 5) {
                        cur++;
                        if (cur > ui_button_count)
                            cur = ui_button_count - 1;
                    }
                    break;
                }
                break;
            case 4:
                x = kev.x;
                y = kev.y;
                for (i = ui_button_count - 1; i <= ui_button_count; i++)
                    if (HIT(i)) {
                        hit = i;
                        break;
                    }
                break;
            }
            if (hit >= 0) {
                ui_widget_highlight(hit, prev);
                cur = prev = hit;
                if (ui_widget_run_button(hit, 0, kev.type == 4)) {
                  if (hit == ui_button_count - 1) {
                    player_key_binding_set(p, default_keys[p][0], 0);
                    player_key_binding_set(p, default_keys[p][1], 1);
                    player_key_binding_set(p, default_keys[p][2], 2);
                    player_key_binding_set(p, default_keys[p][3], 3);
                    player_key_binding_set(p, default_keys[p][4], 4);
                    sel = 0;
                    player_key_bindings_draw(p, 0, x1, y1, x2, y2);
                  }
                } else
                    hit = -1;
            } else if (key_last_scan() != 1 && key_last_scan() != last && sel < 5) {
                last = key_last_scan();
                if (player_key_binding_set(p, last, sel)) {
                    sel++;
                    player_key_bindings_draw(p, sel, x1, y1, x2, y2);
                }
            } else if (cur != prev) {
                ui_widget_highlight(cur, prev);
                prev = cur;
            } else if (kev.type == 4 && x >= x1 + 0xE && y >= cursor_half_h + (cursor_h + (y1 + 0xE)) &&
                       x <= x2 - 0xE &&
                       y <= y1 + 0xE + cursor_h + (cursor_h + cursor_half_h) * 5) {
                sel = (y - (y1 + 0xE + cursor_h + cursor_half_h)) / (cursor_h + cursor_half_h);
                player_key_bindings_draw(p, sel, x1, y1, x2, y2);
            }
        } while (hit != ui_button_count);
        ui_button_count--;
        for (k = 0; k < 5; k++) {
            switch (k) {
            case 0:
                strcpy(keys[k], key_names[player_keys[p].rot_left]);
                break;
            case 1:
                strcpy(keys[k], key_names[player_keys[p].rot_right]);
                break;
            case 2:
                strcpy(keys[k], key_names[player_keys[p].thrust]);
                break;
            case 3:
                strcpy(keys[k], key_names[player_keys[p].fire]);
                break;
            case 4:
                strcpy(keys[k], key_names[player_keys[p].special]);
                break;
            }
            n = strlen(keys[k]);
            for (i = 0; i < n; i++)
                if (keys[k][i] == ' ')
                    keys[k][i] = '_';
        }
        sprintf(line, dat_0a8e5c, p + 1, p + 1, keys[0], keys[1], keys[2], keys[3], keys[4]);
        ini_set(0, line);
        break;

    case 2:                                         /* joystick */
        /* Range joystick (agent md_joy, 24.11): 247 -> 143 not ok (total ok 2943 -> 3072); done:
           half of the square inline (CSE), sy before mid, (unsigned short)(r.w.cx & 0xFFF) tests,
           the second button's fields after the if/else (shared tail as in the original), first
           button fields in the original order, switch (jev.type), run_button test inverted,
           old = prev before the highlight, `j == 0 ? 0x30 : 0xC0` in the wait loop;
           left: registers (button index/bw/x1, the cross: lea vs mov+sub), state++ prompt arg. */
        sprintf(title, dat_0a8e84, (j != 0) + 1);
        x = (w - text_width(title)) / 2 + x1;
        TITLE_POS_FIRST();
        r.x.edx = 1;
        r.h.ah = 0x84;
        int386(0x15, &r, &r);
        if (j)
            found = (r.w.cx & 0xFFF || r.w.dx & 0xFFF) && !(r.x.cflag & 1);
        else
            found = (r.w.ax & 0xFFF || r.w.bx & 0xFFF) && !(r.x.cflag & 1);
        if (found) {
            by = y1 + cursor_h + 0xC;
            by2 = y2 - cursor_h - 0x1C;
            bxl = (x1 + x2) / 2 - (by2 - by) / 2;
            bxr = bxl + (by2 - by);
            set_color(0xD5);
            fill_rect(1, bxl + 1, by + 1, bxr + 1, by2 + 1);
            set_color(0x1E);
            fill_rect(1, bxl, by, bxr, by2);
            set_color(0xD5);
            mid = (bxr - bxl) / 2;
            sy = by + 1 + (by2 - by) / 2;
            sx = bxl + 1 + mid;
            move_to(sx - 4, sy);
            line_to(sx + 4, sy);
            move_to(sx, sy - 4);
            line_to(sx, sy + 4);
            set_color(0x1E);
            sy = by + (by2 - by) / 2;
            sx = bxl + mid;
            move_to(sx - 4, sy);
            line_to(sx + 4, sy);
            move_to(sx, sy - 4);
            line_to(sx, sy + 4);
            joystick_draw_calibration_prompt(state, x1, y1, x2, y2);
        } else {
            sprintf(title, dat_0a8e9c);
            x = (x2 - x1 - text_width(title)) / 2 + x1;
            set_text_colors(0xD5, -1);
            set_text_pos(x + 1, y1 + 1 + (y2 - y1) / 2 - cursor_h);
            draw_text(title);
            set_text_colors(0x1E, -1);
            set_text_pos(x, y1 + (y2 - y1) / 2 - cursor_h);
            draw_text(title);
        }
        if (found) {
            bw = x2 - x1 - 0xCC;
            ui_button_bar[ui_button_count].label = dat_0a8e54;
            ui_button_bar[ui_button_count].x = bw / 4 + x1;
            ui_button_bar[ui_button_count].y = y2 - 0x12;
            ui_button_bar[ui_button_count].w = 0x66;
            ui_button_bar[ui_button_count].h = 0x10;
            ui_button_bar[ui_button_count].hi = 0xF;
            ui_button_bar[ui_button_count].lo = 8;
            ui_button_bar[ui_button_count].enabled = 1;
            ui_button_bar[ui_button_count].color = 7;
            ui_widget_draw(ui_button_count++, 0x1E);
            ui_button_bar[ui_button_count].x = x1 + 0x66 + bw * 3 / 4;
        } else
            ui_button_bar[ui_button_count].x = (x2 - x1 - 0x66) / 2 + x1;
        ui_button_bar[ui_button_count].y = y2 - 0x12;
        ui_button_bar[ui_button_count].w = 0x66;
        ui_button_bar[ui_button_count].h = 0x10;
        ui_button_bar[ui_button_count].color = 7;
        ui_button_bar[ui_button_count].hi = 0xF;
        ui_button_bar[ui_button_count].lo = 8;
        ui_button_bar[ui_button_count].enabled = 1;
        ui_button_bar[ui_button_count].label = dat_0a8e34;
        ui_widget_draw(ui_button_count, 0xC);
        draw_end();
        spr = sprite_init();
        cur = prev = ui_button_count;
        first = found != 0;
        do {
            if (found && get_ticks() >= tick + 100) {
                tick = get_ticks();
                if (j)
                    joystick_draw_readout_and_calibrate(j, bxl, by, bxr, by2, &joy_cal[1][2], &joy_cal[1][3],
                                                        &joy_cal[1][0], &joy_cal[1][1], &x, &y);
                else
                    joystick_draw_readout_and_calibrate(j, bxl, by, bxr, by2, &joy_cal[0][2], &joy_cal[0][3],
                                                        &joy_cal[0][0], &joy_cal[0][1], &x, &y);
                draw_begin();
                if (spr.used) {
                    draw_sprite(&spr);
                    sprite_free(&spr);
                }
                capture_rect(&spr, x - 2, y - 2, x + 2, y + 2);
                set_color(0xC);
                melee_draw_circle(1, x, y, 2, 0, 0xC);
                draw_end();
            }
            if (state < 2 && joy_buttons(j ? 0xC0 : 0x30)) {
                state++;
                joystick_draw_calibration_prompt(state, x1, y1, x2, y2);
                while (joy_buttons(j == 0 ? 0x30 : 0xC0)) {
                    draw_begin();
                    draw_end();
                }
                if (state == 2)
                    joy_present[j] = 1;
            }
            ui_get_event(0x7FFF, &jev);
            hit = -1;
            switch (jev.type) {
            case 1:
                switch (jev.key) {
                case 0x1FF:
                    save_screenshot_pcx();
                    break;
                case 0xD:
                    hit = ui_button_count;
                    break;
                case 0x1B:
                    if (found && joy_present[j])
                        hit = ui_button_count - 1;
                    else
                        hit = ui_button_count;
                    break;
                case 'R':
                case 'r':
                    if (found)
                        hit = ui_button_count - 1;
                    break;
                case 0x14D:
                    if (cur++ > ui_button_count)
                        cur = ui_button_count - 1;
                    break;
                case 0x14B:
                    if (ui_button_count - 1 > cur--)
                        cur = ui_button_count;
                    break;
                }
                break;
            case 4:
                x = jev.x;
                y = jev.y;
                for (i = ui_button_count - first; i <= ui_button_count; i++)
                    if (HIT(i)) {
                        hit = i;
                        break;
                    }
                break;
            }
            if (hit >= 0) {
                ui_widget_highlight(hit, prev);
                cur = prev = hit;
                if (ui_widget_run_button(hit, 0, jev.type == 4)) {
                    if (hit == ui_button_count - 1) {
                        joystick_reset_calibration(j);
                        state = 0;
                        joystick_draw_calibration_prompt(state, x1, y1, x2, y2);
                    }
                } else
                    hit = -1;
            } else if (cur != prev) {
                ui_widget_highlight(cur, prev);
                prev = cur;
            }
        } while (hit != ui_button_count);
        if (found)
            ui_button_count--;
        if (spr.used)
            sprite_free(&spr);
        if (joy_present[j]) {
            sprintf(line, dat_0a8eb4, p + 1, (j != 0) + 1, j ? joy_cal[1][2] : joy_cal[0][2],
                    j ? joy_cal[1][3] : joy_cal[0][3], j ? joy_cal[1][0] : joy_cal[0][0],
                    j ? joy_cal[1][1] : joy_cal[0][1]);
            ini_set(0, line);
        }
        break;

    case 3:                                         /* mouse */
        /* Range mouse (agent, 24.11): 329 -> 101 not ok (total ok 2943 -> 3227); done: switch on
           mev.type (case 1/4), pair-redraw x as (r * 2 + 1) * col without % 2, row y as
           A + (y1 + 0x1A) + 3, .w before .h, no store to y before the second pair redraw;
           left: registers/spills of the radio calls (prototype: on/sel look unsigned at the
           call sites), slot pairing of newr/oldr. */
        sel = 0;
        *(struct text12 *)title = dat_0a8edc;
        x = (w - text_width(title)) / 2 + x1;
        TITLE_COLORS_FIRST();
        col = (w - 0x10) / 6;
        for (k = 1; k <= 4; k++) {
            if (k == 1)
                n = mouse_rel_y;
            else if (k == 2)
                n = mouse_rel_y == 0;
            else if (k == 3)
                n = mouse_rel_x;
            else
                n = mouse_rel_x == 0;
            melee_radio_option_draw(dat_0c13b4[(k - 1) % 2], MOUSE_X(k - 1),
                                    (cursor_h + cursor_half_h) * ((k - 1) / 2) + (y1 + 0x1A) + 3, n, k <= 2);
            ui_button_bar[ui_button_count + k - 1].x = MOUSE_X(k - 1) - 4;
            ui_button_bar[ui_button_count + k - 1].y = (cursor_h + cursor_half_h) * ((k - 1) / 2) + (y1 + 0x16) + 3;
            ui_button_bar[ui_button_count + k - 1].w = text_width(dat_0c13b4[(k - 1) % 2]) + 0xF;
            ui_button_bar[ui_button_count + k - 1].h = 9;
        }
        joystick_axis_setup(sel, 0, x1, y1);
        joystick_axis_setup(sel, 1, x1, y1);
        cur = (mouse_rel_y == 0) + (short)ui_button_count;
        ui_button_count += 4;
        BUTTON(ui_button_count, x1 + (x2 - x1 - 0x66) / 2, dat_0a8e34);
        ui_widget_draw(ui_button_count, 0xC);
        draw_end();
        ya = y1 + 0x1D;
        yb = y1 + 0x1A;
        do {
            ui_get_event(0x7FFF, &mev);
            hit = -1;
            switch (mev.type) {
            case 1:
                switch (mev.key) {
                case 0xD:
                case 0x1B:
                    hit = ui_button_count;
                    break;
                case 0x14B:
                case 0x14D:
                    if (sel == 0) {
                        melee_radio_pair_redraw(mouse_rel_y ? dat_0c13b4[1] : dat_0c13b4[0],
                                                mouse_rel_y ? dat_0c13b4[0] : dat_0c13b4[1],
                                                (mouse_rel_y * 2 + 1) * col + x1 + 0x2D, ya, ((1 - mouse_rel_y) * 2 + 1) * col + x1 + 0x2D, ya);
                        mouse_rel_y = !mouse_rel_y;
                    } else if (sel == 1) {
                        y = cursor_h + cursor_half_h + yb + 3;
                        melee_radio_pair_redraw(mouse_rel_x ? dat_0c13b4[1] : dat_0c13b4[0],
                                                mouse_rel_x ? dat_0c13b4[0] : dat_0c13b4[1],
                                                (mouse_rel_x * 2 + 1) * col + x1 + 0x2D, y, ((1 - mouse_rel_x) * 2 + 1) * col + x1 + 0x2D, y);
                        mouse_rel_x = !mouse_rel_x;
                    }
                    break;
                case 0x148:
                case 0x150:
                case 9:
                    old_sel = sel;
                    if (sel == 0) {
                        sel = 1;
                        oldr = mouse_rel_y == 0;
                        newr = (mouse_rel_x == 0) + 2;
                    } else if (sel == 1) {
                        sel = 0;
                        oldr = (mouse_rel_x == 0) + 2;
                        newr = mouse_rel_y == 0;
                    }
                    draw_begin();
                    joystick_axis_setup(sel, old_sel, x1, y1);
                    melee_radio_option_draw(dat_0c13b4[newr % 2], MOUSE_X(newr),
                                            (cursor_h + cursor_half_h) * sel + ya, 1, 1);
                    melee_radio_option_draw(dat_0c13b4[oldr % 2], MOUSE_X(oldr),
                                            (cursor_h + cursor_half_h) * old_sel + ya, 1, 0);
                    draw_end();
                    break;
                }
                break;
            case 4:
                x = mev.x;
                y = mev.y;
                for (i = ui_button_count - 4; i <= ui_button_count; i++)
                    if (HIT(i)) {
                        hit = i;
                        break;
                    }
                break;
            }
            if (hit == ui_button_count) {
                if (!ui_widget_run_button(hit, 0, mev.type == 4)) {
                    cur = hit;
                    hit = -1;
                }
            } else if (hit >= 0 && hit != cur) {
                draw_begin();
                newr = 4 - (ui_button_count - hit);
                oldr = 4 - (ui_button_count - cur);
                old_sel = sel;
                sel = newr / 2;
                joystick_axis_setup(sel, old_sel, x1, y1);
                if (sel == 0) {
                    prevr = mouse_rel_y == 0;
                    mouse_rel_y = 1 - newr;
                } else {
                    prevr = (mouse_rel_x == 0) + 2;
                    mouse_rel_x = 3 - newr;
                }
                melee_radio_option_draw(dat_0c13b4[newr % 2], MOUSE_X(newr),
                                        (cursor_h + cursor_half_h) * sel + ya, 1, 1);
                melee_radio_option_draw(dat_0c13b4[oldr % 2], MOUSE_X(oldr),
                                        (cursor_h + cursor_half_h) * old_sel + ya, sel != old_sel, 0);
                if (sel != old_sel && newr != prevr)
                    melee_radio_option_draw(dat_0c13b4[prevr % 2], MOUSE_X(prevr),
                                            y1 + 0x1D + prevr / 2 * (cursor_h + cursor_half_h), 0, 0);
                draw_end();
                cur = hit;
            }
        } while (hit != ui_button_count);
        ui_button_count -= 4;
        sprintf(line, dat_0a8ee8, p + 1, mouse_rel_x ? 'R' : 'A', mouse_rel_y ? 'R' : 'A');
        ini_set(0, line);
        break;

    case 4:                                         /* remote: modem or cable */
        field = 1;
        switch (link_kind) {
        case 2:                                     /* modem */
            if (modem_mode != 1 && modem_mode != 2) {
                if (modem_number[0])
                    modem_mode = 1;
                else
                    modem_mode = 2;
            }
            *(struct text12 *)title = dat_0a8f00;
            x = (x2 - x1 - text_width(title)) / 2 + x1;
            TITLE_COLORS_FIRST();
            q = (x2 - x1 - 0x10) / 4;
            modem_serial_settings_dialog(field, 0, x1, y1, x2);
            for (n = 0, k = 1; k <= 4; k++, n++) {
                itoa(dat_0c13bc[k - 1], title, 10);
                melee_radio_option_draw(title, BAUD_X(k - 1), BAUD_YG(k - 1), dat_0c13bc[k - 1] == serial_baud, 1);
                if (dat_0c13bc[k - 1] == serial_baud)
                    baudsel = n;
                ui_button_bar[ui_button_count + k - 1].x = ((k - 1) % 2 * 2 + 1) * q + x1 - 0xC;
                ui_button_bar[ui_button_count + k - 1].y = (k - 1) / 2 * (cursor_h + cursor_half_h) + y1 + 0x29;
                ui_button_bar[ui_button_count + k - 1].w = text_width(title) + 0xF;
                ui_button_bar[ui_button_count + k - 1].h = 9;
            }
            q2 = (x2 - x1 - 0x10) / 4;
            ui_button_count += 4;
            modem_serial_settings_dialog(field, 2, x1, y1, x2);
            ty_mode = y1 + 0x8F;
            for (m = 1; m <= 2; m++) {
                melee_radio_option_draw(dat_0c13ac[m - 1], (m * 2 - 1) * q2 + x1 - 8, ty_mode, 2 - m + 1 == modem_mode, 1);
                ui_button_bar[ui_button_count + m - 1].x = (m * 2 - 1) * q2 + x1 - 0xC;
                ui_button_bar[ui_button_count + m - 1].y = y1 + 0x8B;
                ui_button_bar[ui_button_count + m - 1].w = text_width(dat_0c13ac[m - 1]) + 0xF;
                ui_button_bar[ui_button_count + m - 1].h = 9;
            }
            ui_button_count += 2;
            ui_button_bar[ui_button_count].x = q2 + x1 - 0x18;
            ui_button_bar[ui_button_count].y = y1 + 0x89 + cursor_h + cursor_half_h;
            ui_button_bar[ui_button_count].w = x2 - x1 - q2 * 2;
            ui_button_bar[ui_button_count].h = cursor_h + 2;
            ui_button_count++;
            q3 = (x2 - x1) / 8;
            modem_serial_settings_dialog(field, 1, x1, y1, x2);
            ty_port = y1 + 0x69;
            for (k = 1; k <= 4; k++) {
                strcpy(title, itoa(k, num, 10));
                melee_radio_option_draw(title, PORT_X(k), ty_port, k == serial_port, 1);
                ui_button_bar[ui_button_count + k - 1].x = (k * 2 - 1) * q3 + x1 - 8;
                ui_button_bar[ui_button_count + k - 1].y = y1 + 0x65;
                ui_button_bar[ui_button_count + k - 1].w = text_width(title) + 0xF;
                ui_button_bar[ui_button_count + k - 1].h = 9;
            }
            ui_button_count += 4;
            BUTTON(ui_button_count, x1 + (x2 - x1 - 0x66) / 2, dat_0a8e34);
            ui_widget_draw(ui_button_count, 0xC);
            NUMBER_BOX(modem_draw_number_box);
            draw_end();
            ty_port = y1 + 0x69;
            ty_mode = y1 + 0x8F;
            do {
                ui_get_event(0x7FFF, &dev);
                hit = -1;
                switch (dev.type) {
                case 1:
                    switch (dev.key) {
                    case 0xD:
                    case 0x1B:
                        hit = ui_button_count;
                        break;
                    case ',':
                    case '0': case '1': case '2': case '3': case '4':
                    case '5': case '6': case '7': case '8': case '9':
                        if (modem_mode == 1 && field == 2 && strlen(modem_number) < 0x1F) {
                            modem_number[strlen(modem_number)] = dev.key;
                            modem_number[strlen(modem_number) + 1] = 0;
                            NUMBER_BOX(modem_draw_number_text);
                        } else if ((int)dev.key >= '1' && (int)dev.key <= '4' && field != 2)
                            hit = ui_button_count - 4 + dev.key - '1';
                        break;
                    case 8:
                        if (modem_mode == 1 || strlen(modem_number) != 0) {
                            modem_number[strlen(modem_number) - 1] = 0;
                            NUMBER_BOX(modem_draw_number_text);
                        }
                        break;
                    case 'A':
                    case 'a':
                        hit = ui_button_count - 7;
                        oldf = field;
                        field = 2;
                        modem_serial_settings_dialog(2, oldf, x1, y1, x2);
                        break;
                    case 'D':
                    case 'd':
                        hit = ui_button_count - 6;
                        oldf = field;
                        field = 2;
                        modem_serial_settings_dialog(2, oldf, x1, y1, x2);
                        break;
                    case 0x150:
                    case 9:
                        oldf = field;
                        field = (field + 1) % 3;
                        modem_serial_settings_dialog(field, oldf, x1, y1, x2);
                        break;
                    case 0x148:
                        oldf = field;
                        field = (field + 2) % 3;
                        modem_serial_settings_dialog(field, oldf, x1, y1, x2);
                        break;
                    case 0x14D:
                        switch (field) {
                        case 0:
                            old = baudsel;
                            baudsel = (baudsel + 1) % 4;
                            serial_baud = dat_0c13bc[baudsel];
                            itoa(dat_0c13bc[baudsel], title, 10);
                            itoa(dat_0c13bc[old], title2, 10);
                            melee_radio_pair_redraw(title, title2, BAUD_X(baudsel), BAUD_Y(baudsel),
                                                    BAUD_X(old), BAUD_Y(old));
                            break;
                        case 1:
                            old = serial_port;
                            if (++serial_port > 4)
                                serial_port = 1;
                            itoa(serial_port, title, 10);
                            itoa(old, title2, 10);
                            melee_radio_pair_redraw(title, title2, PORT_X(serial_port), ty_port, PORT_X(old), ty_port);
                            break;
                        case 2:
                            old = modem_mode;
                            if (++modem_mode > 2)
                                modem_mode = 1;
                            melee_radio_pair_redraw(dat_0c13ac[2 - modem_mode], dat_0c13ac[2 - old],
                                                    MODE_X(modem_mode), ty_mode, MODE_X(old), ty_mode);
                            NUMBER_BOX(modem_draw_number_box);
                            break;
                        }
                        break;
                    case 0x14B:
                        switch (field) {
                        case 0:
                            old = baudsel;
                            baudsel = (baudsel + 3) % 4;
                            serial_baud = dat_0c13bc[baudsel];
                            itoa(dat_0c13bc[baudsel], title, 10);
                            itoa(dat_0c13bc[old], title2, 10);
                            melee_radio_pair_redraw(title, title2, BAUD_X(baudsel), BAUD_Y(baudsel),
                                                    BAUD_X(old), BAUD_Y(old));
                            break;
                        case 1:
                            old = serial_port;
                            if (--serial_port == 0)
                                serial_port = 4;
                            itoa(serial_port, title, 10);
                            itoa(old, title2, 10);
                            melee_radio_pair_redraw(title, title2, PORT_X(serial_port), ty_port, PORT_X(old), ty_port);
                            break;
                        case 2:
                            old = modem_mode;
                            if (--modem_mode == 0)
                                modem_mode = 2;
                            melee_radio_pair_redraw(dat_0c13ac[2 - modem_mode], dat_0c13ac[2 - old],
                                                    MODE_X(modem_mode), ty_mode, MODE_X(old), ty_mode);
                            NUMBER_BOX(modem_draw_number_box);
                            break;
                        }
                        break;
                    }
                    break;
                case 4:
                    x = dev.x;
                    y = dev.y;
                    for (i = ui_button_count - 11; i <= ui_button_count; i++)
                        if (HIT(i)) {
                            hit = i;
                            break;
                        }
                    break;
                }
                if (hit == ui_button_count) {
                    if (!ui_widget_run_button(hit, 0, dev.type == 4))
                        hit = -1;
                } else if (hit < 0)
                    ;
                else if (hit >= ui_button_count - 4 && hit <= ui_button_count - 1) {
                    /* a comm port */
                    if (hit != ui_button_count - 4 + serial_port - 1) {
                        oldf = field;
                        field = 1;
                        old = serial_port;
                        serial_port = hit + 1 - ui_button_count + 4;
                        itoa(serial_port, title, 10);
                        itoa(old, title2, 10);
                        melee_radio_pair_redraw(title, title2, PORT_X(serial_port), ty_port, PORT_X(old), ty_port);
                        modem_serial_settings_dialog(1, oldf, x1, y1, x2);
                    }
                } else if (hit >= ui_button_count - 11 && hit <= ui_button_count - 8) {
                    /* a baud rate */
                    if (hit != ui_button_count - 11 + baudsel) {
                        oldf = field;
                        field = 0;
                        old = baudsel;
                        baudsel = hit - ui_button_count + 11;
                        serial_baud = dat_0c13bc[baudsel];
                        itoa(dat_0c13bc[baudsel], title, 10);
                        itoa(dat_0c13bc[old], title2, 10);
                        melee_radio_pair_redraw(title, title2, BAUD_X(baudsel), BAUD_Y(baudsel),
                                                BAUD_X(old), BAUD_Y(old));
                        modem_serial_settings_dialog(0, oldf, x1, y1, x2);
                    }
                } else if (hit >= ui_button_count - 7 && hit <= ui_button_count - 4) {
                    /* Answer, Dial or the number box (= Dial) */
                    if (hit != ui_button_count - 7 + modem_mode - 2) {
                        oldf = field;
                        field = 2;
                        mm = 2 - hit + ui_button_count;
                        mm = hit == ui_button_count - 5 ? mm - 6 : mm - 7;
                        if (mm != modem_mode) {
                            old = modem_mode == 3 ? 2 : modem_mode;
                            modem_mode = mm;
                            melee_radio_pair_redraw(dat_0c13ac[2 - modem_mode], dat_0c13ac[2 - old],
                                                    MODE_X(modem_mode), ty_mode, MODE_X(old), ty_mode);
                            NUMBER_BOX(modem_draw_number_box);
                            modem_serial_settings_dialog(field, oldf, x1, y1, x2);
                        }
                    }
                }
            } while (hit != ui_button_count);
            ui_button_count -= 11;
            if (modem_mode == 2) {
                sprintf(line, dat_0a8f0c, p + 1, serial_port, serial_baud);
                ini_set(0, line);
            } else if (modem_mode == 1) {
                sprintf(line, dat_0a8f28, p + modem_mode, serial_port, serial_baud, modem_number);
                ini_set(0, line);
            }
            break;

        case 1:                                     /* cable */
            *(struct text17 *)title = dat_0a8e08;
            x = (w - text_width(title)) / 2 + x1;
            TITLE_COLORS_FIRST();
            q3 = w / 8;
            ty = y1 + 0x1E;
            for (k = 1; k <= 4; k++) {
                strcpy(title, itoa(k, num, 10));
                melee_radio_option_draw(title, PORT_X(k), ty, k == serial_port, 1);
                ui_button_bar[k + ui_button_count - 1].x = x1 + (k * 2 - 1) * q3 - 8;
                ui_button_bar[k + ui_button_count - 1].y = y1 + 0x1A;
                ui_button_bar[k + ui_button_count - 1].w = text_width(title) + 0xF;
                ui_button_bar[k + ui_button_count - 1].h = 9;
            }
            ui_button_count += 4;
            BUTTON(ui_button_count, x1 + (x2 - x1 - 0x66) / 2, dat_0a8e34);
            ty = y1 + 0x1E;
            ui_widget_draw(ui_button_count, 0xC);
            draw_end();
            do {
                ui_get_event(0x7FFF, &cev);
                hit = -1;
                switch (cev.type) {
                case 1:
                    switch (cev.key) {
                    case 0xD:
                    case 0x1B:
                        hit = ui_button_count;
                        break;
                    case '1':
                        hit = ui_button_count - 4;
                        break;
                    case '2':
                        hit = ui_button_count - 3;
                        break;
                    case '3':
                        hit = ui_button_count - 2;
                        break;
                    case '4':
                        hit = ui_button_count - 1;
                        break;
                    case 0x14D:
                        old = serial_port;
                        if (++serial_port > 4)
                            serial_port = 1;
                        itoa(serial_port, title, 10);
                        itoa(old, title2, 10);
                        melee_radio_pair_redraw(title, title2, PORT_X(serial_port), ty, PORT_X(old), ty);
                        break;
                    case 0x14B:
                        old = serial_port;
                        if (--serial_port == 0)
                            serial_port = 4;
                        itoa(serial_port, title, 10);
                        itoa(old, title2, 10);
                        melee_radio_pair_redraw(title, title2, PORT_X(serial_port), ty, PORT_X(old), ty);
                        break;
                    }
                    break;
                case 4:
                    x = cev.x;
                    y = cev.y;
                    for (i = ui_button_count - 4; i <= ui_button_count; i++)
                        if (HIT(i)) {
                            hit = i;
                            break;
                        }
                    break;
                }
                if (hit == ui_button_count) {
                    if (!ui_widget_run_button(hit, 0, cev.type == 4))
                        hit = -1;
                } else if (hit >= 0 && hit != ui_button_count - 4 + serial_port - 1) {
                    old = serial_port;
                    serial_port = hit + 1 - ui_button_count + 4;
                    itoa(serial_port, title, 10);
                    itoa(old, title2, 10);
                    melee_radio_pair_redraw(title, title2, PORT_X(serial_port), ty, PORT_X(old), ty);
                }
            } while (hit != ui_button_count);
            ui_button_count -= 4;
            sprintf(line, dat_0a8f44, p + 1, serial_port, serial_baud);
            ini_set(0, line);
            break;
        }
        break;
    }
    draw_begin();
    set_color(0);
    fill_rect(2, x1, y1, x2, y2);
    set_clip_rect(0, 0, 0x255, 0x1DF);
    melee_draw_starfield(0x19);
    reset_clip_rect();
    draw_end();
}
