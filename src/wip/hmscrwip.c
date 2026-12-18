/* The HyperMelee menu, SC3.EXE 0x36E40-0x387CF: hyper_melee_screen - the HyperMelee screen.
   Buttons: 0 and 5 the kind of player 1 and 2 (human, computer, remote: each press moves to
   the next), 1-3 and 6-8 their three items (human: keyboard, joystick, mouse; computer:
   standard, good, awesome; remote: modem, network, cable), 4 and 9 the fleet of each side,
   10 fight, 11 quit (or restart during a battle). Every choice is written to LEGEND.INI as a
   line PLAYERn=... (the keyboard with the names of its five keys, the joystick with its
   calibration, the mouse axes - written X then Y while load_player_configs reads Y then X, as in
   the original); pressing the item already chosen opens the setup of the device
   (melee_device_setup_dialogs). Only one player may have the mouse. Fight is enabled when each
   human side has ships. Keys: Enter, Esc, 1 and 2 the fleets, F fight, Q quit (no battle
   running), R restart (a battle running), F1/F12 help, up and down, Print Screen. */
/* Draft (24.11, large-drafts), regions.py: ok 852 of 1691 (frame 0x138) -> ok 1546 of 1761,
   not-ok 215, frame 0x140 as the original (the old count 1691 was cut by trim_tail at our
   shorter listing). What helped, in the original's shape: switch (ev.type) with the key cases
   in the original block order; if (!melee_menu_hidden) {...} else {sel = 10; ...} before
   switch (sel) (case order 10, 4/9, 11) in do/while (sel != 11); if (sel >= 0) {...} else if
   (cur != prev); if (enabled) {...} else sel = -1; if (run_button) {...} else sel = -1 (the
   sel = -1 tails merge); switch (sel) { case 1: case 6: ... } with switch (player_category[p])
   inside; in the side buttons category 1 falls through to 2; x/y for the hover loop, x2/y2
   and j for the click loop; intrinsic strcpy/strlen and switch (k) over the five key fields
   (k, k2 end up in memory as in the original); unsigned short n/p/already/old;
   melee_player_submenu_draw returns unsigned char; melee_no_button_label(p) called without
   prototype; push_draw_origin and fill_rect with int parameters; (unsigned char) constants
   in byte compares; signed char enabled; dat_0c1690 loops as `a != 0 || kind >= 5`; ternaries
   for the joystick handler and calibration (unsigned short joy_cal); cur = prev = K in each
   branch of an if chain; `prev = cur = sel` (cur stored first); declaration order from
   search.py --decls --climb (y after already: 220 -> 215).
   Parked: key fields in source order 0,3,1,2,4 score 5 better, but the original emits the
   case bodies as 0,1,2,3,4 (kept); a char copy of enabled for set_text_colors (+13); p in
   the side buttons as its own variable (+19); x/y reused swapped in the click loop instead of
   x2/y2 (+8, registers of x/y right, j wrong); k for both key loops (frame 0x144).
   Left: mostly register choice (reg ~90) - p/k/i/x/y registers; slot order of the in-memory
   shorts (orig from top prev, cur, k2, k, already, sel, p, p') differs.
   30.11: statement order of the device stores (all orders of each block, scored by regions.py,
   behaviour by Tools/rebuild/eqmelee.py): network `link_kind = 1; kind = 4; serial_baud =
   9600; buttons; dat_0c15f8[p]; modem_mode`, joystick and keyboard `dat_0c15f4[p]` before the
   link_kind test, mouse `dat_0c15f4[p]` first, computer `buttons, kind, dat_0c15f6[p]`:
   262 -> 241 not ok (current regions.py count); every other block of plain stores: 235. The declaration climb from there: nothing. */
#pragma pack(1)
struct ui_widget {                  /* 0x1D bytes */
    int x, y, h, w;                 /* +0x00 */
    signed char enabled;            /* +0x10 */
    char pad11[0xC];
};
struct ev {
    unsigned type;                  /* 1 key, 2 mouse move, 4 click */
    unsigned key;
    int f8;
    short x, y;                     /* +0x0C */
    int f10;
};
struct player_input {
    void *buttons;
    unsigned char kind;             /* 1-3 human, 4 remote, 5-7 computer */
};
#pragma pack()

extern struct ui_widget ui_button_bar[];
extern int ui_button_count;
extern short tooltip_hover;
extern struct player_input player_input[2];
extern unsigned char player_category[2];
extern char dat_0c15f4[2], dat_0c15f6[2], dat_0c15f8[2];
extern unsigned short dat_0c15f2;
extern char dat_0c15ee, dat_0c15ef;
extern char melee_menu_hidden;
extern unsigned short melee_state;
extern short link_active;
extern char link_kind;
extern short melee_player[2][28];
extern unsigned short melee_score[2];
extern unsigned short dat_0c1690[2];
extern unsigned short dat_0e5e3e;
extern int modem_mode, serial_port, serial_baud;
extern char modem_number[];
struct player_keys {
    int rot_left, rot_right, thrust, fire, special;
};
extern struct player_keys player_keys[2];
extern char *key_names[];
extern unsigned short joy_cal[2][4];
extern char mouse_rel_x, mouse_rel_y;
extern char dat_0a8c58[];
extern char dat_0a8dd4[];           /* "%4d" */
extern char dat_0a8ee8[];           /* "PLAYER%d=MOUSE %c %c\r\n" */
extern char dat_0a8f0c[];           /* "PLAYER%d=MODEM %d %5d A\r\n" */
extern char dat_0a8f28[];           /* "PLAYER%d=MODEM %d %5d D%s\r\n" */
extern char dat_0a8f44[];           /* "PLAYER%d=CABLE %d %5d\r\n" */
extern char dat_0a8f5c[];           /* "PLAYER%d=KEYBOARD%d %s %s %s %s %s\r\n" */
extern char dat_0a8f84[];           /* "PLAYER%d=AWESOME" */
extern char dat_0a8f98[];           /* "PLAYER%d=GOOD" */
extern char dat_0a8fa8[];           /* "PLAYER%d=STANDARD\r\n" */
extern char dat_0a8fbc[];           /* "PLAYER%d=JOYSTICK%d %3d %3d %3d %3d\r\n" */
extern char dat_0a8fe4[];           /* "PLAYER%d=STANDARD" */
extern char dat_0a8ff8[];           /* "PLAYER%d=GOOD\r\n" */
extern char dat_0a9008[];           /* "PLAYER%d=NETWORK\r\n" */
extern char dat_0a901c[];           /* "PLAYER%d=AWESOME\r\n" */
extern char dat_0a9030[];           /* "PLAYER%d=KEYBOARD%d %s %s %s %s %s\r\n" */
extern char dat_0a9058[];           /* "PLAYER%d=JOYSTICK%d %3d %3d %3d %3d\r\n" */

char interface_is_running(void);
void melee_fleets_load_both(void);
void melee_menubar_setup(void);
void melee_menubar_redraw(short sel);
unsigned char melee_player_submenu_draw(unsigned short p, unsigned short sel, unsigned char flag);
int ui_get_event(int mask, struct ev *e);
void show_help_screen(char which);
void save_screenshot_pcx(void);
void ui_tooltip_set_hover(void);
void ui_tooltip_draw(void);
void ui_tooltip_erase(void);
void ui_tooltip_free(void);
void ui_tooltip_reset(void);
void ui_widget_highlight(short i, short old);
char ui_widget_run_button(short n, char *label, char use_mouse);
void ui_widget_draw_label(short i, short color);
char *melee_no_button_label();
int sprintf(char *buf, char *fmt, ...);
unsigned int strlen(char *s);
char *strcpy(char *d, char *s);
#pragma intrinsic(strcpy, strlen)
void ini_set(short at_end, char *line);
void ini_delete(char *key);
void player1_button_state(void);
void player2_button_state(void);
void joy1_button_state(void);
void joy2_button_state(void);
void mouse_button_state(void);
void net_melee_frame_sync(void);
void push_draw_origin(int x, int y);
void pop_draw_origin(void);
int draw_picture_id(unsigned id);
void *load_font(int n);
int set_text_outline_color(int c);
void set_text_colors(int fg, int bg);
int text_width(char *s);
void set_text_pos(int x, int y);
void draw_text(char *s);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
void draw_begin(void);
void draw_end(void);
void melee_device_setup_dialogs(unsigned short p);
void melee_fleet_setup_screen(unsigned short side);
void melee_clear_screen(void);
void game_main_loop(void);
void music_set_sequence_volume(short n, unsigned char v, int ms);
void delay_ticks(int n);
void melee_play_menu_music(void);
void melee_end(unsigned char reason);
char melee_restart_confirm_dialog(void);
void set_draw_origin(short x, short y);

#define HUMAN(k) ((k) == (unsigned char)1 || (k) == (unsigned char)2 || (k) == (unsigned char)3)
#define HIT(i, X, Y) ((X) >= ui_button_bar[i].x && (X) <= ui_button_bar[i].x + ui_button_bar[i].w && \
                      (Y) >= ui_button_bar[i].y && (Y) <= ui_button_bar[i].y + ui_button_bar[i].h)
/* the button of fleet 2 is shown (with the score of side 2) unless the other player is remote */
#define FLEET2_REFRESH(txt) { \
    old = ui_button_bar[9].enabled; \
    ui_button_bar[9].enabled = player_input[1].kind == (unsigned char)4 ? 0 : dat_0c15ee; \
    if (old != ui_button_bar[9].enabled) { \
        push_draw_origin(ui_button_bar[9].x + 1, ui_button_bar[9].y + 1); \
        draw_picture_id((ui_button_bar[9].enabled == 0) + 0x28); \
        pop_draw_origin(); \
        load_font(2); \
        set_text_outline_color(-1); \
        set_text_colors(ui_button_bar[9].enabled ? 10 : 7, (ui_button_bar[9].enabled != 0) - 1); \
        sprintf(txt, dat_0a8dd4, melee_score[1]); \
        set_text_pos(ui_button_bar[9].x + 0x22 - text_width(txt), ui_button_bar[9].y + 0x1C); \
        if (ui_button_bar[9].enabled) { \
            set_color(0); \
            fill_rect(2, ui_button_bar[9].x + 0x10, ui_button_bar[9].y + 0x1A, \
                      ui_button_bar[9].x + 0x21, ui_button_bar[9].y + 0x21); \
        } \
        draw_text(txt); \
    } }
/* the names of the five keys of player p, spaces as '_' */
#define KEY_NAMES(p, k) { \
    for (k = 0; k < 5; k++) { \
        switch (k) { \
        case 0: strcpy(keys[k], key_names[player_keys[p].rot_left]); break; \
        case 1: strcpy(keys[k], key_names[player_keys[p].rot_right]); break; \
        case 2: strcpy(keys[k], key_names[player_keys[p].thrust]); break; \
        case 3: strcpy(keys[k], key_names[player_keys[p].fire]); break; \
        case 4: strcpy(keys[k], key_names[player_keys[p].special]); break; \
        } \
        n = strlen(keys[k]); \
        for (i = 0; i < n; i++) \
            if (keys[k][i] == ' ') \
                keys[k][i] = '_'; \
    } }
#define FIGHT_PICTURE(off) { \
    if (off) { \
        if (ui_button_bar[10].enabled) { \
            push_draw_origin(ui_button_bar[10].x + 1, ui_button_bar[10].y + 1); \
            draw_picture_id(0x25); \
            pop_draw_origin(); \
            ui_button_bar[10].enabled = 0; \
        } \
    } else if (!ui_button_bar[10].enabled) { \
        push_draw_origin(ui_button_bar[10].x + 1, ui_button_bar[10].y + 1); \
        draw_picture_id(0x24); \
        pop_draw_origin(); \
        ui_button_bar[10].enabled = 1; \
    } }
#define JOY_BUTTONS(p) { \
    player_input[p].buttons = p ? (player_category[0] == 0 && dat_0c15f4[0] == (unsigned char)2 ? \
                                   joy2_button_state : joy1_button_state) : joy1_button_state; \
    if (p == 0 && player_category[1] == 0 && dat_0c15f4[1] == (unsigned char)2) \
        player_input[1].buttons = joy2_button_state; }
#define JOY_CAL(p, j) (p ? joy_cal[1][j] : joy_cal[0][j])

void hyper_melee_screen(void)
{
    struct ev ev;
    char line[80], keys[5][13], txt[60], txt2[60];
    short i, sel, cur, prev, k, k2, x, y2, x2, j;
    unsigned short n, p, already;
    short y;
    unsigned short old;

    if (!interface_is_running())
        melee_fleets_load_both();
    for (i = 0; i < 2; i++)
        dat_0c1690[i] = melee_player[i][0] != 0 || player_input[i].kind >= (unsigned char)5;
    melee_menubar_setup();
    if (ui_button_bar[10].enabled)
        cur = prev = 10;
    else if (dat_0c15ee)
        cur = prev = 4;
    else
        cur = prev = 11;
    melee_menubar_redraw(cur);
    do {
        if (!melee_menu_hidden) {
            sel = -1;
            ui_get_event(0x7FFF, &ev);
            switch (ev.type) {
            case 1:
                switch (ev.key) {
                case 0x1FF:
                    save_screenshot_pcx();
                    break;
                case 0x13B:
                case 0x186:
                    show_help_screen(9);
                    break;
                case 'F':
                case 'f':
                    sel = 10;
                    break;
                case 'R':
                case 'r':
                    if (melee_state != 0)
                        sel = 11;
                    break;
                case 0x1B:
                    sel = 11;
                    break;
                case '1':
                    sel = 4;
                    break;
                case '2':
                    sel = 9;
                    break;
                case 'Q':
                case 'q':
                    if (melee_state == 0)
                        sel = 11;
                    break;
                case 0xD:
                    sel = cur;
                    break;
                case 0x148:
                    do
                        cur = (cur - 1 + ui_button_count) % ui_button_count;
                    while (!ui_button_bar[cur].enabled);
                    break;
                case 0x150:
                    do
                        cur = (cur + 1) % ui_button_count;
                    while (!ui_button_bar[cur].enabled);
                    break;
                }
                break;
            case 2:
                x = ev.x;
                y = ev.y;
                tooltip_hover = -1;
                for (i = 0; i < ui_button_count; i++)
                    if (HIT(i, x, y)) {
                        tooltip_hover = i;
                        break;
                    }
                ui_tooltip_set_hover();
                break;
            case 4:
                x2 = ev.x;
                y2 = ev.y;
                for (j = 0; j < ui_button_count; j++)
                    if (HIT(j, x2, y2)) {
                        sel = j;
                        break;
                    }
                break;
            }
            ui_tooltip_draw();
            if (sel >= 0) {
                ui_tooltip_erase();
                if (ui_button_bar[sel].enabled) {
                    ui_widget_highlight(sel, prev);
                    if (sel == 1 || sel == 2 || sel == 3 || sel == 6 || sel == 7 || sel == 8) {
                        p = sel == 1 || sel == 2 || sel == 3 ? 0 : 1;
                        already = melee_player_submenu_draw(p, sel, 0);
                        switch (sel) {
                        case 1:
                        case 6:
                            switch (player_category[p]) {
                            case 0:
                                ui_button_bar[p ? 3 : 8].enabled = 1;
                                player_input[p].kind = 1;
                                dat_0c15f4[p] = 1;
                                player_input[p].buttons = p ? player2_button_state : player1_button_state;
                                if (melee_state == 0 && p)
                                    link_kind = 0;
                                KEY_NAMES(p, k);
                                sprintf(line, dat_0a8f5c, p + 1, p + 1, keys[0], keys[1], keys[2], keys[3], keys[4]);
                                ini_set(0, line);
                                break;
                            case 1:
                                sprintf(line, dat_0a8f84, p + 1);
                                ini_delete(line);
                                sprintf(line, dat_0a8f98, p + 1);
                                ini_delete(line);
                                sprintf(line, dat_0a8fa8, p + 1);
                                ini_set(0, line);
                                player_input[p].kind = 5;
                                dat_0c15f6[p] = 5;
                                player_input[p].buttons = 0;
                                break;
                            case 2:
                                if (!link_active || !melee_state) {
                                    player_input[p].kind = 4;
                                    player_input[p].buttons = net_melee_frame_sync;
                                    modem_mode = dat_0c15f2;
                                    link_kind = 2;
                                    dat_0c15f8[p] = 2;
                                    FIGHT_PICTURE(dat_0c1690[1 - p] == 0 && HUMAN(player_input[1 - p].kind));
                                    if (modem_mode == 2 || modem_mode != 1 && !modem_number[0]) {
                                        sprintf(line, dat_0a8f0c, p + 1, serial_port, serial_baud);
                                        ini_set(0, line);
                                    } else if (modem_mode == 1 || modem_number[0]) {
                                        sprintf(line, dat_0a8f28, p + 1, serial_port, serial_baud, modem_number);
                                        ini_set(0, line);
                                    }
                                }
                                break;
                            }
                            break;
                        case 2:
                        case 7:
                            switch (player_category[p]) {
                            case 0:
                                ui_button_bar[p ? 3 : 8].enabled = 1;
                                if (melee_state == 0 && p)
                                    link_kind = 0;
                                player_input[p].kind = 2;
                                dat_0c15f4[p] = 2;
                                JOY_BUTTONS(p);
                                sprintf(line, dat_0a8fbc, p + 1, p + 1, JOY_CAL(p, 2), JOY_CAL(p, 3), JOY_CAL(p, 0), JOY_CAL(p, 1));
                                ini_set(0, line);
                                break;
                            case 1:
                                sprintf(line, dat_0a8fe4, p + 1);
                                ini_delete(line);
                                sprintf(line, dat_0a8f84, p + 1);
                                ini_delete(line);
                                sprintf(line, dat_0a8ff8, p + 1);
                                ini_set(0, line);
                                player_input[p].kind = 6;
                                player_input[p].buttons = 0;
                                dat_0c15f6[p] = 6;
                                break;
                            case 2:
                                if (!link_active || !melee_state) {
                                    player_input[p].kind = 4;
                                    dat_0c15f8[p] = 3;
                                    player_input[p].buttons = net_melee_frame_sync;
                                    link_kind = 3;
                                    sprintf(line, dat_0a9008, p + 1);
                                    ini_set(0, line);
                                }
                                break;
                            }
                            break;
                        case 3:
                        case 8:
                            switch (player_category[p]) {
                            case 0:
                                if (player_input[1 - p].kind != (unsigned char)3) {
                                    if (melee_state == 0 && p)
                                        link_kind = 0;
                                    player_input[p].kind = 3;
                                    dat_0c15f4[p] = 3;
                                    player_input[p].buttons = mouse_button_state;
                                    sprintf(line, dat_0a8ee8, p + 1, mouse_rel_x ? 'R' : 'A', mouse_rel_y ? 'R' : 'A');
                                    ini_set(0, line);
                                    if (player_category[1 - p] == 0) {
                                        ui_button_bar[p ? 3 : 8].enabled = 0;
                                        melee_player_submenu_draw(1 - p, 0, 1);
                                    }
                                } else {
                                    ui_widget_highlight(prev, sel);
                                    sel = -1;
                                }
                                break;
                            case 1:
                                sprintf(line, dat_0a8f98, p + 1);
                                ini_delete(line);
                                sprintf(line, dat_0a8fe4, p + 1);
                                ini_delete(line);
                                sprintf(line, dat_0a901c, p + 1);
                                ini_set(0, line);
                                player_input[p].buttons = 0;
                                player_input[p].kind = 7;
                                dat_0c15f6[p] = 7;
                                break;
                            case 2:
                                if (!link_active || !melee_state) {
                                    link_kind = 1;
                                    player_input[p].kind = 4;
                                    serial_baud = 9600;
                                    player_input[p].buttons = net_melee_frame_sync;
                                    dat_0c15f8[p] = 1;
                                    modem_mode = 3;
                                    sprintf(line, dat_0a8f44, p + 1, serial_port, 9600);
                                    ini_set(0, line);
                                }
                                break;
                            }
                            break;
                        }
                        if (sel >= 0) {
                            prev = cur = sel;
                            if (ui_widget_run_button(sel, dat_0a8c58, ev.type == 4)) {
                                draw_begin();
                                ui_widget_draw_label(10, ui_button_bar[10].enabled ? 0x1E : 0x4C);
                                melee_player_submenu_draw(p, sel, 1);
                                draw_end();
                                if (already && !(link_active && melee_state && (sel == 6 || sel == 7 || sel == 8))) {
                                    ui_tooltip_free();
                                    melee_device_setup_dialogs(p);
                                    if (melee_state == 0 && player_category[1] == (unsigned char)2) {
                                        if (sel == 6)
                                            dat_0c15f2 = dat_0e5e3e = modem_mode;
                                        else if (sel == 8)
                                            dat_0e5e3e = modem_mode;
                                    }
                                    ui_tooltip_reset();
                                } else if ((sel == 6 || sel == 8) && melee_state == 0)
                                    dat_0e5e3e = modem_mode;
                            } else
                                sel = -1;
                        }
                    } else if (sel == 0 || sel == 5) {
                        p = sel != 0;
                        switch (player_category[p]) {
                        case 0:
                            ui_button_bar[p ? 3 : 8].enabled = 1;
                            switch (dat_0c15f6[p]) {
                            case 5:
                                sprintf(line, dat_0a8fa8, p + 1);
                                break;
                            case 6:
                                sprintf(line, dat_0a8ff8, p + 1);
                                break;
                            case 7:
                                sprintf(line, dat_0a901c, p + 1);
                                break;
                            }
                            ini_set(0, line);
                            player_input[p].buttons = 0;
                            player_input[p].kind = dat_0c15f6[p];
                            player_category[p] = 1;
                            break;
                        case 1:
                            ui_button_bar[p ? 3 : 8].enabled = 1;
                            if (p && melee_state == 0) {
                                player_input[p].buttons = net_melee_frame_sync;
                                modem_mode = dat_0e5e3e;
                                switch (dat_0c15f8[p]) {
                                case 2:
                                    if (modem_mode == 2)
                                        sprintf(line, dat_0a8f0c, p + 1, serial_port, serial_baud);
                                    else if (modem_mode == 1)
                                        sprintf(line, dat_0a8f28, p + 1, serial_port, serial_baud, modem_number);
                                    break;
                                case 3:
                                    sprintf(line, dat_0a9008, p + 1);
                                    break;
                                case 1:
                                    sprintf(line, dat_0a8f44, p + 1, serial_port, serial_baud);
                                    break;
                                }
                                link_kind = dat_0c15f8[p];
                                ini_set(0, line);
                                player_input[p].kind = 4;
                                player_category[p] = 2;
                                FLEET2_REFRESH(txt);
                                break;
                            }
                            /* fall through */
                        case 2:
                            if (melee_state == 0 || player_category[p] != (unsigned char)2) {
                                if (melee_state == 0 && player_category[p] == (unsigned char)2)
                                    link_kind = 0;
                                ui_button_bar[p ? 3 : 8].enabled = player_input[p].kind != (unsigned char)3;
                                switch (dat_0c15f4[p]) {
                                case 1:
                                    player_input[p].buttons = p ? player2_button_state : player1_button_state;
                                    KEY_NAMES(p, k2);
                                    sprintf(line, dat_0a9030, p + 1, p + 1, keys[0], keys[1], keys[2], keys[3], keys[4]);
                                    break;
                                case 2:
                                    JOY_BUTTONS(p);
                                    sprintf(line, dat_0a9058, p + 1, p + 1, JOY_CAL(p, 2), JOY_CAL(p, 3), JOY_CAL(p, 0), JOY_CAL(p, 1));
                                    break;
                                case 3:
                                    player_input[p].buttons = mouse_button_state;
                                    sprintf(line, dat_0a8ee8, p + 1, mouse_rel_x ? 'R' : 'A', mouse_rel_y ? 'R' : 'A');
                                    ini_set(0, line);
                                    break;
                                }
                                ini_set(0, line);
                                player_input[p].kind = dat_0c15f4[p];
                                if (melee_state == 0 && player_category[p] == (unsigned char)2)
                                    FLEET2_REFRESH(txt2);
                                player_category[p] = 0;
                                if (melee_state == 0)
                                    dat_0e5e3e = modem_mode;
                            }
                            break;
                        }
                        dat_0c1690[p] = melee_player[p][0] != 0;
                        FIGHT_PICTURE(dat_0c1690[p] == 0 && HUMAN(player_input[p].kind) ||
                                      dat_0c1690[1 - p] == 0 && HUMAN(player_input[1 - p].kind));
                        prev = cur = sel;
                        if (ui_widget_run_button(sel, melee_no_button_label(p), ev.type == 4)) {
                            draw_begin();
                            ui_widget_draw_label(10, ui_button_bar[10].enabled ? 0x1E : 0x4C);
                            melee_player_submenu_draw(p, sel, 1);
                            draw_end();
                        } else
                            sel = -1;
                    } else {
                        prev = cur = sel;
                        if (!ui_widget_run_button(sel, 0, ev.type == 4))
                            sel = -1;
                    }
                } else
                    sel = -1;
            } else if (cur != prev) {
                ui_tooltip_erase();
                ui_widget_highlight(cur, prev);
                prev = cur;
            }
        } else {
            sel = 10;
            melee_menu_hidden = 0;
        }
        switch (sel) {
        case 10:
            ui_tooltip_free();
            if (player_input[1].kind == (unsigned char)4)
                melee_clear_screen();
            if (melee_state == 0)
                dat_0c15ef = dat_0c15ee;
            game_main_loop();
            for (i = 0; i < 2; i++)
                dat_0c1690[i] = melee_player[i][0] != 0 || player_input[i].kind >= (unsigned char)5 && !interface_is_running();
            if (melee_state != 0)
                dat_0c15ee = 0;
            else {
                music_set_sequence_volume(-2, 0, 2000);
                delay_ticks(2000);
                melee_play_menu_music();
                dat_0c15ee = dat_0c15ef;
                if (ui_button_bar[10].enabled)
                    cur = prev = 10;
                else if (dat_0c15ef)
                    cur = prev = 4;
                else
                    cur = prev = 11;
            }
            if (!interface_is_running() || dat_0c1690[0] && dat_0c1690[1]) {
                melee_menubar_setup();
                melee_menubar_redraw(cur);
            } else {
                set_draw_origin(0, 0);
                sel = 11;
            }
            ui_tooltip_reset();
            break;
        case 4:
        case 9:
            ui_tooltip_free();
            melee_fleet_setup_screen(sel != 4);
            for (i = 0; i < 2; i++)
                dat_0c1690[i] = melee_player[i][0] != 0 || player_input[i].kind >= (unsigned char)5;
            ui_tooltip_reset();
            melee_menubar_setup();
            melee_menubar_redraw(cur);
            break;
        case 11:
            if (melee_state != 0 && !interface_is_running()) {
                if (melee_restart_confirm_dialog()) {
                    music_set_sequence_volume(-2, 0, 2000);
                    delay_ticks(2000);
                    melee_play_menu_music();
                    melee_end(0);
                    ui_button_bar[0].enabled = 1;
                    ui_button_bar[1].enabled = 1;
                    ui_button_bar[2].enabled = 1;
                    ui_button_bar[3].enabled = 1;
                    dat_0c15ee = dat_0c15ef;
                    ui_button_bar[4].enabled = dat_0c15ee;
                    ui_button_bar[9].enabled = player_input[1].kind == (unsigned char)4 ? 0 : dat_0c15ee;
                    if (ui_button_bar[10].enabled)
                        cur = prev = 10;
                    else if (dat_0c15ee)
                        cur = prev = 4;
                    else
                        cur = prev = 11;
                    melee_menubar_redraw(cur);
                }
                sel = -1;
            }
            break;
        }
    } while (sel != 11);
    ui_tooltip_erase();
}
