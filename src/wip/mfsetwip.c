/* The fleet editor of HyperMelee, SC3.EXE 0x3A280-0x3BD9F: melee_fleet_setup_screen - editing
   the fleet of side `side`. Buttons from B = ui_button_count: the 7 catalogue rows (B..B+6),
   the arrows up and down (B+7, B+8), Save, Load, Reset, Done (B+9..B+12 = N; Load enabled when
   the fleet directory has files), the two score bars (N+1, N+2, not counted).
   A click on a catalogue row adds that ship class when the score allows; a click in the fleet
   (or Enter on a slot) removes the ship there; holding the mouse over an arrow for 150 ms (or
   the highlight for 225 ms) scrolls the catalogue (melee_fleet_list_navigate). Keys: the cursor
   keys move the highlight over the rows and buttons or, from the side, over the fleet slots (as
   in melee_ship_select_screen); D or Esc Done, R Reset, L the button N-3 (Save) and S the button
   N-2 (Load) - the letters are swapped against the tooltips, as in the original. When the
   counts of the ship classes do not add up the slots are refilled with slot numbers, as in
   melee_ship_select_screen. Done marks the sides of human players with ships as ready
   (dat_0c1690). ui_button_count is left 5 below N. No caller uses the result (eax is whatever
   ui_tooltip_erase leaves): void here; hmscrwip.c still declares it int.
   Status (regions.py, 24.11): ok 611 (of 1607 counted) -> 1627 of 1783, not ok 156;
   frame 0x6c -> 0x70 (= original).
   What helped: switch (ev.type) / switch (ev.key) with the cases in the original block order;
   do { } while (sel != N) with `continue` for the jumps to the end; `old = cur; cur = f(old, ..)`
   in the three cursor cases (no separate result variable); `--hilite == M + 1` and
   `++hilite > N` on the global; one short `sel` for the hit tests too (`sel -= N - buttons`
   before navigate, `hover = prev = sel = hilite`) - only then sel gets edi; the catalogue
   counter `n` int (unsigned short: sel loses edi to the idiv); the switch over the
   navigation keys; reuse of locals as in the original: mx/my are the side and slot counters
   of the refill loop, sum/k the row and the counter of the catalogue walk (frame 0x70);
   `kind == (char)1` (byte compares); `if (sel >= 0 && t_arrow >= 0 && ..) .. else` in the
   mouse rest; `if (ev.key) { sel = -1; if (ev.key) post }` (the original tests twice);
   statement order of the prologue and of the two .h stores; operand order of a few
   comparisons and of the cx sums; declaration order (search.py --decls --climb).
   Parked (locally right, globally worse by 40-100): `melee_player[s][0] = melee_score[s] = 0`
   (the original computes the row before the score store); `(signed char)bar[N-2].enabled ==
   fleet_dir_has_files()` (the original compares in 32 bits).
   Also tried, worse: `sel = sel - N + buttons` (the original's form of the in-place edi
   arithmetic), separate cost/score locals, reusing old/n as c/i/cls; the declaration climb
   found nothing from the frame-matched order (one round).
   Left (mostly register choice eax<->edx/ebx<->ecx, not slots): the y argument of
   fleet_slot_find_nearest from the rows, cost + score, prev/hover in the hilite branches,
   M vs prev in `M + 3 <= prev`; the second `je` after `sel = -1` goes one instruction
   further in the original.
   30.11: the field stores of both button loops reordered (statement climb, search.py --lines
   --climb --regions): 191 -> 187 not ok by the current regions.py count (it counted 156 on
   24.11); all orders of every block of plain stores (build/v/ss2/perm_block.py, behaviour by
   eqmelee.py): 174; the declaration climb (2 rounds) and flipping the cx/cy sums found nothing.
   Behaviour: Tools/rebuild/eqmelee.py - equivalent, 93-97% of the original covered. */
#include "../mfleet.h"

#pragma pack(1)
struct ev {
    unsigned type;                  /* 1 key, 2 mouse move, 4 click */
    unsigned key;
    int f8;
    short x, y;                     /* +0x0C */
    int f10;
};
struct player_input {
    void *buttons;
    unsigned char kind;
};
#pragma pack()

extern short dat_0c198c;
extern short melee_catalogue_hilite; /* the highlighted button */
extern short tooltip_hover;
extern short melee_class_count;
extern unsigned short dat_0c1698[2]; /* the score limit of each side */
extern struct player_input player_input[2];
extern char dat_0a909c[], dat_0a90a4[], dat_0a90b0[], dat_0a90c0[], dat_0a90d0[], dat_0a90e4[];

void melee_starfield_init(void);
void melee_starfield_free(void);
char fleet_dir_has_files(void);
void save_fleet_dialog(void);
char load_fleet_dialog(void);
int get_ticks(void);
void ui_tooltip_reset(void);
void ui_tooltip_erase(void);
void ui_tooltip_draw(void);
int ui_get_event(int mask, struct ev *e);
void ui_post_event(int type, int arg);
void save_screenshot_pcx(void);
int fleet_slot_find_nearest(short skip, short x, short y, short dx, short dy);
void ui_widget_draw_label(short i, short color);
void ui_widget_highlight(short i, short old);
char ui_widget_run_button(short n, char *label, char use_mouse);
short fleet_ship_slot_grab(short x, short y, short slot, short remove, short shift);
unsigned melee_fleet_list_navigate(unsigned short dir);
void replace_color_rect(int x, int y, int w, int h, char from, char to);
int mouse_get_state(short *px, short *py);

#define M (ui_button_count - melee_catalogue_buttons)
#define N ui_button_count
#define HIT(i, px, py) ((px) >= ui_button_bar[i].x && (px) <= ui_button_bar[i].x + ui_button_bar[i].w && \
                        (py) >= ui_button_bar[i].y && (py) <= ui_button_bar[i].y + ui_button_bar[i].h)

void melee_fleet_setup_screen(unsigned short side)
{
    struct ev ev;
    short c, i, sel, old, prev, hover, cur, on_slots, flash, mx, my, cx, cy;
    unsigned short sum, k, cls;
    int n;
    int t_arrow, t_hover, t_flash;

    t_arrow = -1;
    dat_0c198c = 10000;
    on_slots = 0;
    cur = -1;
    melee_starfield_init();
    melee_catalogue_buttons = 6;
    melee_edit_side = side;
    for (i = 0; i < 7; i++) {
        ui_button_bar[N + i].x = 0x259;
        ui_button_bar[N + i].label = dat_0a9090;
        ui_button_bar[N + i].y = i * 0x23 + 0x15;
        ui_button_bar[N + i].w = 0x24;
        ui_button_bar[N + i].h = 0x23;
        ui_button_bar[N + i].enabled = 1;
        ui_button_bar[N + i].tooltip = (unsigned)dat_0a9090;
    }
    for (i = 0; i < melee_catalogue_buttons; i++) {
        ui_button_bar[i + N + 7].x = 0x259;
        ui_button_bar[i + N + 7].w = 0x24;
        ui_button_bar[i + N + 7].label = dat_0a9090;
        ui_button_bar[i + N + 7].h = 0x24;
        ui_button_bar[i + N + 7].tooltip = (unsigned)dat_0a9090;
        ui_button_bar[i + N + 7].color = 7;
        ui_button_bar[i + N + 7].hi = 0xF;
        ui_button_bar[i + N + 7].lo = 0x4D;
        ui_button_bar[i + N + 7].enabled = 1;
    }
    ui_button_bar[N + 7].y = 3;
    ui_button_bar[N + 8].y = 0x109;
    ui_button_bar[N + 9].y = 0x147;
    ui_button_bar[N + 10].y = 0x16D;
    ui_button_bar[N + 8].h = 0x12;
    ui_button_bar[N + 7].h = 0x12;
    ui_button_bar[N + 10].enabled = fleet_dir_has_files();
    N += melee_catalogue_buttons + 6;
    ui_button_bar[N - 1].y = 0x193;
    ui_button_bar[N].y = 0x1B9;
    for (i = N + 1; i <= N + 2; i++) {
        ui_button_bar[i].x = 0x259;
        ui_button_bar[i].w = 0x24;
        ui_button_bar[i].h = 7;
    }
    ui_button_bar[N + 1].y = 0x11D;
    ui_button_bar[N + 2].y = 0x12D;
    ui_button_bar[N].label = dat_0a9090;
    ui_button_bar[N - 1].label = dat_0a9090;
    ui_button_bar[N].tooltip = (unsigned)dat_0a909c;
    ui_button_bar[N - 1].tooltip = (unsigned)dat_0a90a4;
    ui_button_bar[N - 2].tooltip = (unsigned)dat_0a90b0;
    ui_button_bar[N - 3].tooltip = (unsigned)dat_0a90c0;
    ui_button_bar[N + 1].tooltip = (unsigned)(melee_edit_side ? dat_0a90d0 : dat_0a90e4);
    ui_button_bar[N + 2].tooltip = (unsigned)(melee_edit_side ? dat_0a90e4 : dat_0a90d0);
    fleet_catalogue_update_row_labels();
    for (i = 0; i < 27; i++)
        get_cached_picture(melee_class_info[i].icon, 1);
    for (mx = 0; mx < 2; mx++) {
        sum = 0;
        for (c = 0; c < 27; c++)
            sum += melee_player[mx][1 + c];
        if ((player_input[mx].kind == (char)1 || player_input[mx].kind == (char)2 || player_input[mx].kind == (char)3) &&
            melee_player[mx][0] != sum) {
            for (i = 0; i < 25; i++)
                melee_names[mx][i] = -1;
            k = 0;
            for (c = 0; c < 27; c++)
                for (my = 0; my < melee_player[mx][1 + c]; my++) {
                    melee_names[mx][k] = k;
                    k++;
                }
        }
    }
    melee_catalogue_hilite = prev = N;
    t_hover = get_ticks();
    hover = -1;
    flash = 0;
    ui_tooltip_reset();
    melee_fleet_screen_redraw();
    do {
        ui_get_event(0x7FFF, &ev);
        sel = -1;
        switch (ev.type) {
        case 1:
            switch (ev.key) {
            case 0x1FF:
                save_screenshot_pcx();
                break;
            case 'L':
            case 'l':
                sel = N - 3;
                hover = -1;
                break;
            case 'S':
            case 's':
                sel = N - 2;
                hover = -1;
                break;
            case 'R':
            case 'r':
                sel = N - 1;
                hover = -1;
                break;
            case 0x1B:
            case 'D':
            case 'd':
                sel = N;
                hover = -1;
                break;
            case 0xD:
                if (on_slots) {
                    mx = melee_slot_pos[cur].x;
                    my = melee_slot_pos[cur].y;
                    sel = N + 1;
                } else
                    sel = melee_catalogue_hilite;
                break;
            case 0x148:
            case 0x150:
                if (on_slots) {
                    old = cur;
                    cur = fleet_slot_find_nearest(old, cx, (ev.key == 0x148 ? -0x28 : 0x28) + melee_slot_pos[old].y, 0, ev.key == 0x148 ? -1 : 1);
                    if (cur < 0) {
                        cur = fleet_slot_find_nearest(old, melee_slot_pos[old].x, ev.key == 0x148 ? 0x1DF : 0, 0, ev.key == 0x148 ? -1 : 1);
                        if (cur < 0)
                            cur = old;
                    }
                    cx = (melee_slot_pos[old].x + melee_slot_pos[cur].x) / 2;
                    cy = (melee_slot_pos[cur].y + melee_slot_pos[old].y) / 2;
                    if (flash) {
                        flash = 0;
                        fleet_draw_ship_slot(1, -1, melee_names[melee_edit_side][old], old);
                    }
                } else if (ev.key == 0x148) {
                    if (--melee_catalogue_hilite == M + 1)
                        melee_catalogue_hilite = M;
                    else if (melee_catalogue_hilite == M - 7)
                        melee_catalogue_hilite = M + 1;
                    else if (melee_catalogue_hilite == M)
                        melee_catalogue_hilite = N;
                } else if (ev.key == 0x150) {
                    if (++melee_catalogue_hilite > N)
                        melee_catalogue_hilite = M + 1;
                    else if (melee_catalogue_hilite == M + 2)
                        melee_catalogue_hilite = M - 6;
                    else if (melee_catalogue_hilite == M + 1)
                        melee_catalogue_hilite = M + 2;
                }
                break;
            case 0x14B:
            case 0x14D:
                if (!on_slots) {
                    cur = fleet_slot_find_nearest(-1, ev.key == 0x14D ? 0 : ui_button_bar[melee_catalogue_hilite].x,
                                                  ui_button_bar[melee_catalogue_hilite].h / 2 + ui_button_bar[melee_catalogue_hilite].y, 0, 0);
                    if (cur >= 0) {
                        cx = melee_slot_pos[cur].x;
                        cy = melee_slot_pos[cur].y;
                        on_slots = 1;
                        draw_begin();
                        ui_tooltip_erase();
                        flash = 0;
                        t_flash = -1;
                        if (melee_catalogue_hilite < M + 1)
                            fleet_catalogue_draw_hover_row(melee_catalogue_hilite);
                        else if (melee_catalogue_hilite > M + 2)
                            ui_widget_draw_label(melee_catalogue_hilite, 0x1E);
                        draw_end();
                    }
                } else {
                    old = cur;
                    cur = fleet_slot_find_nearest(old, melee_slot_pos[old].x, cy, ev.key == 0x14D ? 1 : -1, 0);
                    if (cur < 0) {
                        if (flash)
                            fleet_draw_ship_slot(1, -1, melee_names[melee_edit_side][old], old);
                        on_slots = 0;
                        cur = -1;
                        flash = 0;
                        draw_begin();
                        ui_tooltip_erase();
                        if (melee_catalogue_hilite < M + 1)
                            replace_color_rect(ui_button_bar[melee_catalogue_hilite].x, ui_button_bar[melee_catalogue_hilite].y,
                                               ui_button_bar[melee_catalogue_hilite].w, ui_button_bar[melee_catalogue_hilite].h, 0, 0xC);
                        else if (melee_catalogue_hilite > M + 2)
                            ui_widget_draw_label(melee_catalogue_hilite, 0xC);
                        ui_tooltip_set_hover();
                        draw_end();
                    } else {
                        cx = (melee_slot_pos[cur].x + melee_slot_pos[old].x) / 2;
                        cy = (melee_slot_pos[old].y + melee_slot_pos[cur].y) / 2;
                        if (flash) {
                            flash = 0;
                            fleet_draw_ship_slot(1, -1, melee_names[melee_edit_side][old], old);
                        }
                    }
                }
                break;
            case 0x147:
            case 0x149:
            case 0x14F:
            case 0x151:
                if (!on_slots) {
                    cur = fleet_slot_find_nearest(-1, ev.key == 0x149 || ev.key == 0x151 ? 0 : ui_button_bar[melee_catalogue_hilite].x,
                                                  (ev.key == 0x147 || ev.key == 0x149 ? -ui_button_bar[melee_catalogue_hilite].h : ui_button_bar[melee_catalogue_hilite].h * 3) / 2 + ui_button_bar[melee_catalogue_hilite].y, 0, 0);
                    if (cur >= 0) {
                        cx = melee_slot_pos[cur].x;
                        cy = melee_slot_pos[cur].y;
                        draw_begin();
                        on_slots = 1;
                        ui_tooltip_erase();
                        t_flash = -1;
                        flash = 0;
                        if (melee_catalogue_hilite < M + 1)
                            fleet_catalogue_draw_hover_row(melee_catalogue_hilite);
                        else if (melee_catalogue_hilite > M + 2)
                            ui_widget_draw_label(melee_catalogue_hilite, 0x1E);
                        ui_tooltip_set_hover();
                        draw_end();
                    }
                } else {
                    old = cur;
                    cur = fleet_slot_find_nearest(old, melee_slot_pos[old].x, melee_slot_pos[old].y,
                                                  ev.key == 0x149 || ev.key == 0x151 ? 1 : -1, ev.key == 0x14F || ev.key == 0x151 ? 1 : -1);
                    if (cur < 0) {
                        cur = fleet_slot_find_nearest(old,
                            ev.key == 0x14F || ev.key == 0x147 ? melee_slot_pos[old].x + 0x90 : melee_slot_pos[old].x - 0x90,
                            ev.key == 0x14F || ev.key == 0x151 ? melee_slot_pos[old].y - 400 : melee_slot_pos[old].y + 400,
                            ev.key == 0x149 || ev.key == 0x151 ? 1 : -1, ev.key == 0x14F || ev.key == 0x151 ? 1 : -1);
                        if (cur < 0)
                            cur = old;
                    }
                    if (cur == old) {
                        if (flash)
                            fleet_draw_ship_slot(1, -1, melee_names[melee_edit_side][old], old);
                        draw_begin();
                        ui_tooltip_erase();
                        on_slots = 0;
                        cur = -1;
                        flash = 0;
                        if (melee_catalogue_hilite < M + 1)
                            replace_color_rect(ui_button_bar[melee_catalogue_hilite].x, ui_button_bar[melee_catalogue_hilite].y,
                                               ui_button_bar[melee_catalogue_hilite].w, ui_button_bar[melee_catalogue_hilite].h, 0, 0xC);
                        else if (melee_catalogue_hilite > M + 2)
                            ui_widget_draw_label(melee_catalogue_hilite, 0xC);
                        ui_tooltip_set_hover();
                        draw_end();
                    } else {
                        cx = (melee_slot_pos[old].x + melee_slot_pos[cur].x) / 2;
                        cy = (melee_slot_pos[old].y + melee_slot_pos[cur].y) / 2;
                        if (flash) {
                            flash = 0;
                            fleet_draw_ship_slot(1, -1, melee_names[melee_edit_side][old], old);
                        }
                    }
                }
                break;
            }
            break;
        case 2:
            mx = ev.x;
            my = ev.y;
            tooltip_hover = sel;
            for (i = M - 6; i <= M + 2; i++)
                if (HIT(i, mx, my)) {
                    sel = i;
                    break;
                }
            for (i = M - 6; i <= N + 2; i++)
                if (HIT(i, mx, my)) {
                    tooltip_hover = i;
                    break;
                }
            if (hover >= 0 && sel != hover)
                fleet_catalogue_draw_hover_row(hover);
            if (sel == M + 1 || sel == M + 2) {
                t_arrow = get_ticks();
                if (get_ticks() >= t_hover + 0x96) {
                    t_hover = get_ticks();
                    if (melee_class_count > 7) {
                        sel -= N - melee_catalogue_buttons;
                        ev.key = melee_fleet_list_navigate(sel);
                        if (ev.key) {
                            sel = -1;
                            if (ev.key) {
                                ui_post_event(1, ev.key);
                                break;
                            }
                        }
                    }
                    sel = -1;
                }
            } else if (sel >= 0) {
                draw_begin();
                ui_tooltip_erase();
                if (sel != hover)
                    replace_color_rect(ui_button_bar[sel].x, ui_button_bar[sel].y, ui_button_bar[sel].w, ui_button_bar[sel].h, 0, 0xC);
                if (melee_catalogue_hilite > M + 2)
                    ui_widget_draw_label(melee_catalogue_hilite, 0x1E);
                ui_tooltip_set_hover();
                draw_end();
                hover = melee_catalogue_hilite = prev = sel;
                sel = -1;
                t_hover = get_ticks();
                ui_tooltip_set_hover();
                break;
            }
            hover = -1;
            t_hover = get_ticks();
            ui_tooltip_set_hover();
            break;
        case 4:
            mx = ev.x;
            my = ev.y;
            for (i = M - 6; i <= N; i++)
                if (HIT(i, mx, my)) {
                    sel = i;
                    break;
                }
            if (mx < 0x256)
                sel = N + 1;
            break;
        }
        ui_tooltip_draw();
        if (sel >= 0) {
            if (sel >= M + 1)
                ui_tooltip_erase();
            if (flash && cur >= 0) {
                flash = 0;
                fleet_draw_ship_slot(1, -1, melee_names[melee_edit_side][cur], cur);
            }
            if (sel < M + 1 && melee_player[melee_edit_side][0] < 25) {
                sum = sel - (M - 6);
                n = 0;
                if (sum < melee_class_count)
                    for (k = 0; k <= sum; k++) {
                        while (!melee_class_info[cls = (n + melee_catalogue_top[melee_edit_side]) % 25].available)
                            n++;
                        n++;
                    }
                if (prev > M + 2)
                    ui_widget_draw_label(prev, 0x1E);
                if (sum < melee_class_count) {
                    if (melee_class_info[cls].cost + melee_score[melee_edit_side] <= dat_0c1698[melee_edit_side])
                        fleet_roster_add_ship(cls);
                    fleet_draw_scores();
                    t_arrow = -1;
                    continue;
                }
            } else if (sel > N && melee_player[melee_edit_side][0]) {
                fleet_ship_slot_grab(mx, my, -1, 1, 1);
                fleet_draw_scores();
                if (ev.type == 1) {
                    cur = fleet_slot_find_nearest(-1, cx, cy, 0, 0);
                    if (cur < 0) {
                        draw_begin();
                        ui_tooltip_erase();
                        on_slots = 0;
                        if (melee_catalogue_hilite < M + 1)
                            replace_color_rect(ui_button_bar[melee_catalogue_hilite].x, ui_button_bar[melee_catalogue_hilite].y,
                                               ui_button_bar[melee_catalogue_hilite].w, ui_button_bar[melee_catalogue_hilite].h, 0, 0xC);
                        else if (melee_catalogue_hilite > M + 2)
                            ui_widget_draw_label(melee_catalogue_hilite, 0xC);
                        ui_tooltip_set_hover();
                        draw_end();
                        cur = -1;
                        t_arrow = -1;
                        flash = 0;
                        continue;
                    }
                }
            } else if (ui_button_bar[sel].enabled) {
                if (sel >= N - 3) {
                    if (M + 3 <= prev) {
                        if (prev == M + 4 && !ui_button_bar[M + 4].enabled)
                            goto act;
                        ui_widget_highlight(sel, prev);
                        melee_catalogue_hilite = prev = sel;
                        if (!ui_widget_run_button(sel, 0, ev.type == 4))
                            sel = -1;
                    } else {
                        draw_begin();
                        ui_widget_draw_label(sel, 0xC);
                        draw_end();
                        melee_catalogue_hilite = prev = sel;
                        if (!ui_widget_run_button(sel, 0, ev.type == 4))
                            sel = -1;
                    }
                }
            act:
                if (sel == N - 1) {
                    for (i = 0; i < 25; i++)
                        melee_names[melee_edit_side][i] = -1;
                    for (i = 0; i < 27; i++)
                        melee_player[melee_edit_side][1 + i] = 0;
                    melee_player[melee_edit_side][0] = 0;
                    melee_score[melee_edit_side] = 0;
                    melee_fleet_screen_redraw();
                } else if (sel == N - 2) {
                    load_fleet_dialog();
                    melee_fleet_screen_redraw();
                } else if (sel == N - 3) {
                    save_fleet_dialog();
                    if (ui_button_bar[N - 2].enabled == fleet_dir_has_files()) {
                        ui_button_bar[N - 2].enabled = fleet_dir_has_files();
                        melee_fleet_screen_redraw();
                    }
                }
                tooltip_hover = -1;
            }
            t_arrow = -1;
        } else if (prev != melee_catalogue_hilite) {
            ui_tooltip_erase();
            if (melee_catalogue_hilite >= M + 3) {
                if (hover >= 0 && melee_catalogue_hilite >= 0 && hover != melee_catalogue_hilite) {
                    fleet_catalogue_draw_hover_row(hover);
                    hover = -1;
                    t_hover = get_ticks();
                }
                if (prev < M + 3) {
                    if (prev >= M + 6) {
                        draw_begin();
                        ui_widget_draw_label(prev, 0x1E);
                        draw_end();
                    }
                    prev = -1;
                }
                if (M + 4 == melee_catalogue_hilite && !ui_button_bar[M + 4].enabled)
                    ui_post_event(1, ev.key);
                else {
                    ui_widget_highlight(melee_catalogue_hilite, prev);
                    prev = melee_catalogue_hilite;
                }
                t_arrow = -1;
            } else {
                if (prev >= M + 3)
                    ui_widget_draw_label(prev, 0x1E);
                if (hover >= 0 && melee_catalogue_hilite >= 0 && hover != melee_catalogue_hilite && prev < M + 1)
                    fleet_catalogue_draw_hover_row(hover);
                if (melee_catalogue_hilite >= M + 1 && melee_catalogue_hilite <= M + 2) {
                    if (t_arrow >= 0) {
                        if (get_ticks() >= t_arrow + 0xE1) {
                            if (hover >= 0 && melee_catalogue_hilite >= 0 && hover != melee_catalogue_hilite)
                                fleet_catalogue_draw_hover_row(hover);
                            if (melee_class_count > 7) {
                                ev.key = melee_fleet_list_navigate(melee_catalogue_hilite - N + melee_catalogue_buttons);
                                if (ev.key)
                                    switch (ev.key) {
                                    case 0xD:
                                    case 0x1B:
                                    case 0x147:
                                    case 0x148:
                                    case 0x149:
                                    case 0x14B:
                                    case 0x14D:
                                    case 0x14F:
                                    case 0x150:
                                    case 0x151:
                                        ui_post_event(1, ev.key);
                                    }
                            }
                            t_arrow = -1;
                            prev = melee_catalogue_hilite;
                            hover = -1;
                            t_hover = get_ticks();
                            continue;
                        }
                    } else
                        t_arrow = get_ticks();
                    hover = -1;
                    t_hover = get_ticks();
                } else if (M + 1 > melee_catalogue_hilite) {
                    draw_begin();
                    ui_tooltip_erase();
                    replace_color_rect(ui_button_bar[melee_catalogue_hilite].x, ui_button_bar[melee_catalogue_hilite].y,
                                       ui_button_bar[melee_catalogue_hilite].w, ui_button_bar[melee_catalogue_hilite].h, 0, 0xC);
                    ui_tooltip_set_hover();
                    draw_end();
                    hover = prev = sel = melee_catalogue_hilite;
                    t_arrow = -1;
                }
            }
        } else if (on_slots) {
            if (get_ticks() >= t_flash + (flash ? 0x19 : 100)) {
                fleet_draw_ship_slot(1, flash ? -1 : 0x12, melee_names[melee_edit_side][cur], cur);
                flash = !flash;
                t_flash = get_ticks();
            }
        } else {
            mouse_get_state(&mx, &my);
            sel = -1;
            for (i = M + 1; i <= M + 2; i++)
                if (HIT(i, mx, my)) {
                    sel = i;
                    break;
                }
            if (sel >= 0 && t_arrow >= 0 && melee_class_count > 7) {
                if (hover >= 0 && sel >= 0 && sel != hover)
                    fleet_catalogue_draw_hover_row(hover);
                if (get_ticks() >= t_arrow + 0x96) {
                    if (melee_class_count > 7) {
                        ev.key = melee_fleet_list_navigate(sel - N + melee_catalogue_buttons);
                        if (ev.key)
                            switch (ev.key) {
                            case 0xD:
                            case 0x1B:
                            case 0x147:
                            case 0x148:
                            case 0x149:
                            case 0x14B:
                            case 0x14D:
                            case 0x14F:
                            case 0x150:
                            case 0x151:
                                ui_post_event(1, ev.key);
                            }
                    }
                    t_arrow = -1;
                }
            } else
                t_arrow = get_ticks();
        }
    } while (sel != N);
    if ((player_input[1].kind == (char)1 || player_input[1].kind == (char)2 || player_input[1].kind == (char)3) &&
        melee_player[1][0])
        dat_0c1690[1] = 1;
    if ((player_input[0].kind == (char)1 || player_input[0].kind == (char)2 || player_input[0].kind == (char)3) &&
        melee_player[0][0])
        dat_0c1690[0] = 1;
    N -= melee_catalogue_buttons - 1;
    melee_starfield_free();
    ui_tooltip_erase();
}
