/* SC3.EXE 0x30A10-0x30ECF: main_menu_loop. */
#include <i86.h>

#pragma pack(1)
struct ui_widget {                  /* 0x1D bytes */
    int x, y, h, w;                 /* +0x00 */
    char enabled;                   /* +0x10 */
    char pad11[0xC];
};
struct ship_class {                 /* 0x16 bytes */
    short available;
    char pad2[0x14];
};
struct player_input {               /* 5 bytes */
    void *buttons;
    char kind;                      /* +0x04: 1 keyboard, 2 joystick, ... */
};
struct ev {
    unsigned type;                  /* 1 key, 2 mouse move, 4 click */
    unsigned key;                   /* +0x04 */
    int f8;
    short x, y;                     /* +0x0C */
    int f10;
};
#pragma pack()

extern struct ui_widget ui_button_bar[];
extern int ui_button_count;
extern short tooltip_hover;
extern short melee_class_count;
extern struct ship_class melee_classes[27];
extern unsigned char joy_present[2];
extern struct player_input player_input[2];
extern char dat_0c15f4[2];
extern unsigned char player_category[2];
extern int modem_mode;
extern short dat_0e5e3e;
extern short link_active;
extern char dat_0b4858[];           /* "C:\SC3\" */
extern char dat_0a8c94[];           /* "RESTART.DAT" */

void ui_main_menu_draw(short sel);
int load_player_configs(void);
int int386(int n, union REGS *in, union REGS *out);
void player1_button_state(void);
void player2_button_state(void);
unsigned char player_category_from_device(unsigned short n);
short get_draw_depth(void);
void draw_end(void);
int mouse_get_state(short *px, short *py);
void set_cursor_arrow(void);
void ui_tooltip_reset(void);
char any_save_file_exists(void);
void show_help_screen(char which);
int ui_get_event(int mask, struct ev *e);
void save_screenshot_pcx(void);
void ui_tooltip_set_hover(void);
void ui_tooltip_draw(void);
void ui_tooltip_erase(void);
void ui_widget_highlight(short i, short old);
char ui_widget_run_button(short n, char *label, char use_mouse);
void ui_tooltip_free(void);
void hyper_melee_screen(void);
void ini_save(char *home);
void init_game_subsystems(void);
int read_picture_header(int id);
char load_game(char *name);
char load_game_dialog(void);
void sub_010320(void);
void game_interface_loop(void);
void shutdown_game_subsystems(void);
void sub_013ff0(char slow);
void mouse_wait_release(void);
void net_send_quit(void);
int net_link_abort(unsigned char a, char show);

void main_menu_loop(void)
{
    struct ev ev;
    short i;
    short cur;
    short prev;
    short sel;
    short mx;
    short my;
    union REGS r;

    ui_main_menu_draw(0);
    load_player_configs();
    prev = 0;
    melee_class_count = 0;
    cur = 0;
    for (i = 0; i < 27; i++)
        if (melee_classes[i].available)
            melee_class_count++;
    r.x.edx = 1;
    r.x.eax = 0x8400;
    int386(0x15, &r, &r);
    joy_present[0] &= (!(r.x.cflag & 1) && (r.x.eax & 0xFFF) && (r.x.ebx & 0xFFF));
    r.x.edx = 1;
    r.x.eax = 0x8400;
    int386(0x15, &r, &r);
    joy_present[1] &= (!(r.x.cflag & 1) && (r.x.ecx & 0xFFF) && (r.x.edx & 0xFFF));
    for (i = 0; i < 2; i++)
        if (player_input[i].kind == (char)2 && !joy_present[i]) {
            player_input[i].kind = 1;
            player_input[i].buttons = i ? player2_button_state : player1_button_state;
            dat_0c15f4[i] = 1;
            player_category[i] = player_category_from_device(i);
        }
    mx = 0x140;
    my = 0xF0;
    if (get_draw_depth())
        draw_end();
    mouse_get_state(&mx, &my);
    set_cursor_arrow();
    dat_0e5e3e = modem_mode;
    ui_tooltip_reset();
    if (!any_save_file_exists())
        show_help_screen(7);
    do {
        ui_get_event(0x7FFF, &ev);
        sel = -1;
        switch (ev.type) {
        case 1:
            switch (ev.key) {
            case 0x1FF:
                save_screenshot_pcx();
                break;
            case 0x13B:
            case 0x186:
                show_help_screen(8);
                break;
            case 0x1B:
                sel = 4;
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
            mx = ev.x;
            my = ev.y;
            tooltip_hover = sel;
            for (i = 0; i < ui_button_count; i++)
                if (mx >= ui_button_bar[i].x && mx <= ui_button_bar[i].x + ui_button_bar[i].w &&
                    my >= ui_button_bar[i].y && my <= ui_button_bar[i].y + ui_button_bar[i].h) {
                    tooltip_hover = i;
                    break;
                }
            ui_tooltip_set_hover();
            break;
        case 4:
            mx = ev.x;
            my = ev.y;
            for (i = 0; i < ui_button_count; i++)
                if (mx >= ui_button_bar[i].x && mx <= ui_button_bar[i].x + ui_button_bar[i].w &&
                    my >= ui_button_bar[i].y && my <= ui_button_bar[i].y + ui_button_bar[i].h) {
                    sel = i;
                    break;
                }
            break;
        }
        ui_tooltip_draw();
        if (sel >= 0) {
            ui_tooltip_erase();
            if (ui_button_bar[sel].enabled) {
                ui_widget_highlight(sel, prev);
                cur = sel;
                prev = sel;
                if (!ui_widget_run_button(sel, 0, ev.type == 4))
                    sel = -1;
            } else
                sel = -1;
        } else if (cur != prev) {
            ui_tooltip_erase();
            ui_widget_highlight(cur, prev);
            prev = cur;
        }
        switch ((unsigned short)sel) {
        case 0:
            ui_tooltip_free();
            hyper_melee_screen();
            ini_save(dat_0b4858);
            goto redraw;
        case 1:
        case 2:
            ui_tooltip_free();
            init_game_subsystems();
            read_picture_header(2);
            if (sel == 1 && load_game(dat_0a8c94) || sel == 2 && load_game_dialog()) {
                if (sel == 1)
                    sub_010320();
                game_interface_loop();
            }
            shutdown_game_subsystems();
            goto redraw;
        case 3:
            ui_tooltip_free();
            sub_013ff0(0);
        redraw:
            ui_main_menu_draw(cur);
            mouse_wait_release();
            ui_tooltip_reset();
            break;
        }
    } while (sel != 4);
    ui_tooltip_erase();
    if (link_active) {
        net_send_quit();
        net_link_abort(1, 0);
    }
}
