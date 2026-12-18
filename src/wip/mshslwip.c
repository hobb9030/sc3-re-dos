/* The fleet editor of HyperMelee, SC3.EXE 0x3BDA0-0x3CE69: melee_ship_select_screen - choosing
   the next ship of side `side` from its fleet slots. *slot < 0: the player chooses - with the
   mouse (a click on a ship or on the button), or with the cursor keys over the slots (the ship
   under the cursor flashes; diagonal keys, Home/End/PgUp/PgDn, jump across; leaving the slots
   returns to the button), Enter takes it, Esc or the button (Exit, or Configure Hardware in the
   game) gives up (*slot = -1). *slot 0..24: that slot is taken at once (the computer); 30: the
   computer of the game chooses (pictures 0x30 and 0x2E/0x2F, up to 100 s or a key); other: the
   choice of the remote player is received. Before that, if the counts of the ship classes do
   not add up to the fleet size the slots are refilled - with the slot numbers themselves, not
   the classes (as in the original). The result is *done (set when a ship was taken). */
/* Draft (24.11, regions.py): ok 428 -> 1047 of 1101 original instructions, not-ok ~625 -> 69,
   frame 0x8c equal. What helped:
   - switch (ev.type) { case 1: switch (ev.key) ... case 2: ... case 4: } with the key cases in
     the order 0x1FF, 0x1B, 0xD, Up/Down, Left/Right, diagonals (block order = case order);
   - no `ns`: `old = cur; cur = fleet_slot_find_nearest(old, ...)`, a separate old per key group
     (three slots in the original); diagonal dx/dy written out in both calls;
   - the original reuses its variables: mx/my (edi/esi all through) are also the text position
     of "Opponent" and the inner counter of the refill loop; t holds 1 - side (`other`). This
     is what gives mx/my their registers and fixes the frame;
   - `my = melee_player[side][1 + c]; c = 27; break;` (the dead load is in the original), n
     unsigned short, side unsigned short (as the caller mlaunch.c), `sum != melee_player[..]`;
   - sel = -1 inside both branches of the *slot < 0 test; button fields color, hi, lo, enabled;
   - case 2/4 compare mx/my and `mx < 0x256`; `if (sel >= 0) ... else if (hilite != prev)
     ... else if (on_slots && ...)`; operand order of the cx/cy averages (flip.py search);
   - melee_catalogue_hilite is the names.csv name of dat_0e5fe6 (reloc counted otherwise).
   Left: register choice of short-lived temps (ev.key loads, sel CSE before run_button), the
   0 argument spilled at the second Up/Down call; t-as-other sits in its slot, (int)mx in ecx
   (the original: the other way round). Decl-order climb (2 rounds): nothing better than 69.
   30.11: the "Opponent" block has no variable for the other side: the original keeps 1 - side
   in ebx (never stored to t's slot), i.e. the source wrote ships[1 - side] and
   melee_names[1 - side][melee_device[1 - side]] and the compiler made one CSE of it - that
   block now matches. Alone it costs a 0x98 frame (75); old3 declared after my (decl climb,
   5 rounds) gives 53 not-ok with a 0x90 frame. The one extra slot: at the second Up/Down
   call the 0 argument is CSE'd into a spilled temp (ev.key takes ecx, 0 takes ebx), the
   original loads ev.key into ebx and xors ecx. Tried without effect: (short)0, `!=` forms,
   `if (cur < 0 && (cur = ...) < 0)`, two flat ifs, int key/type, other variables for old.
   ui_tooltip_set_hover() last in the diagonal "leave the slots" branch, as in Left/Right
   (statement climb): 51; sel = melee_catalogue_hilite = prev = -1: 50; then a declaration
   climb from there (search.py --decls --split --climb --regions, 6 rounds) found an order
   with the original 0x8c frame: 47. The previous text (69 not-ok, frame 0x8c, t = 1 - side) is in build/v/ss2/mshslwip_69.c.
   04.12: regions.py maps slots one to one, so the 47 hide that the short locals sit in other
   slots: try.py --exact 208 lines, 162 wrong relocations. Original, highest first: cy, side,
   sel, old2, prev, cur, flash, cx, n, old, on_slots, old3 (ints below: temps 0x4a..0x3e, t 0x3a).
   Memory references per slot, weighted by loop depth, are the same as the original for every
   variable (build/v/ss3/cnt.py), so the uses are right; the order comes from the two Shell sorts
   over ALL temps of the function (OW cgsrtlst.c: per gap the chains are bubble-sorted, the last
   pass is stable), i.e. from the compiler temps - the same ones that differ in the 47. A
   declaration climb by --exact (old2 right after flash) gives 161 lines but 50 not-ok
   (build/v/ss3/zss1_161.c). Tried without effect: my-- forms, sel/hilite/prev store forms,
   operand order of cy for old2/old3, forms of the button-bar y argument, c merged into i (126).
   A 3-hour anneal of the declaration order and of 14 toggles (build/v/ss3/anneal.py, score
   exact + 2 * not-ok) kept no toggle and moved the declarations: --exact 127 lines (the struct
   and short slots line up), 50 not-ok - taken, the slots are needed for bytes. */
#include "../mfleet.h"

#pragma pack(1)
struct ev {
    unsigned type;                  /* 1 key, 2 mouse move, 4 click */
    unsigned key;
    int f8;
    short x, y;                     /* +0x0C */
    int f10;
};
struct mobj {
    char pad[0x3F];
    char *owner;                    /* +0x3F: the ship record, +0x2D its energy */
};
#pragma pack()

extern short melee_device[2];
extern short dat_0c198c;
extern short melee_catalogue_hilite; /* the highlighted button */
extern short tooltip_hover;
extern int cursor_h;
extern char dat_0a90f0[];           /* "Configure Hardware" */
extern char dat_0a9104[];           /* "Exit" */
extern char dat_0a910c[];           /* "Opponent" */
extern char dat_0a9118[];           /* "Remote selecting ship" */

void ui_tooltip_reset(void);
void ui_tooltip_erase(void);
void ui_tooltip_draw(void);
void ui_tooltip_set_hover(void);
void melee_starfield_init(void);
void melee_get_player_ships(struct mobj **a, struct mobj **b);
int get_ticks(void);
void set_cursor_arrow(void);
void melee_play_battle_music(void);
int ui_get_event(int mask, struct ev *e);
void save_screenshot_pcx(void);
int fleet_slot_find_nearest(short skip, short x, short y, short dx, short dy);
void ui_widget_draw_label(short i, short color);
void ui_widget_highlight(short i, short old);
char ui_widget_run_button(short n, char *label, char use_mouse);
short fleet_ship_slot_grab(short x, short y, short slot, short remove, short shift);
int poll_event(void);
int poll_input_event(void);
void mouse_wait_release(void);
short net_recv_msg(void);
void melee_message_banner(unsigned short color, char *s);
void hide_mouse_cursor(void);
void ui_widget_draw(short i, short color);

char melee_ship_select_screen(short *slot, short *done, unsigned short side)
{
    short i;
    struct ev ev;
    short old;
    short c;
    short prev;
    char buf[32];
    short cur;
    short on_slots;
    short flash;
    short my;
    short sel;
    short cx;
    short cy;
    short mx;
    short old2;
    struct mobj *ships[2];
    unsigned short sum;
    int t;
    unsigned short n;
    short old3;

    clear_screen(0);
    ui_tooltip_reset();
    if (*slot != 30 || !interface_is_running()) {
        set_draw_origin(0, 0);
        dat_0c198c = 10000;
        if (melee_device[0] == -1 && melee_device[1] == -1)
            melee_starfield_init();
        melee_draw_starfield(0x19);
        draw_sprite(get_cached_picture(5, 1));
        ui_button_bar[ui_button_count].x = 0x259;
        ui_button_bar[ui_button_count].y = 0x1B9;
        ui_button_bar[ui_button_count].w = 0x24;
        ui_button_bar[ui_button_count].h = 0x24;
        ui_button_bar[ui_button_count].color = 7;
        ui_button_bar[ui_button_count].hi = 0xF;
        ui_button_bar[ui_button_count].lo = 0x4D;
        ui_button_bar[ui_button_count].enabled = 1;
        ui_button_bar[ui_button_count].label = dat_0a9090;
        ui_button_bar[ui_button_count].tooltip = (unsigned)(interface_is_running() ? dat_0a90f0 : dat_0a9104);
        if (*slot < 0)
            for (i = ui_button_count; i <= ui_button_count; i++)
                ui_widget_draw(i, 0x1E);
        else
            for (i = ui_button_count; i <= ui_button_count; i++)
                ui_widget_draw(i, i == ui_button_count ? 0xC : 0x1E);
        load_font(2);
        melee_get_player_ships(&ships[0], &ships[1]);
        if (*slot != 30) {
            if (ships[1 - side] && ships[1 - side]->owner[0x2D]) {
                sprintf(buf, dat_0a910c);
                mx = (0x29 - text_width(buf)) / 2 + 599;
                my = 0xDE - cursor_h;
                my--;
                set_text_pos(mx + 1, my + 1);
                set_text_colors(0xD5, -1);
                draw_text(buf);
                set_text_pos(mx, my);
                set_text_colors(0x1E, -1);
                draw_text(buf);
                set_draw_origin(0x259, 0xDE);
                draw_sprite(get_cached_picture(0x31, 1));
                set_draw_origin(0x25A, 0xDF);
                draw_sprite(get_cached_picture(melee_class_info[melee_names[1 - side][melee_device[1 - side]]].icon, 1));
            }
            set_draw_origin(0, 0);
        }
        if (*slot < 0)
            sel = melee_catalogue_hilite = prev = -1;
        else {
            sel = -1;
            prev = melee_catalogue_hilite = ui_button_count;
        }
        melee_edit_side = side;
        sum = 0;
        for (c = 0; c < 27; c++)
            sum += melee_player[side][1 + c];
        if (sum != melee_player[side][0]) {
            for (i = 0; i < 25; i++)
                melee_names[side][i] = -1;
            n = 0;
            for (c = 0; c < 27; c++)
                for (my = 0; my < melee_player[side][1 + c]; my++) {
                    if (n == 25) {
                        if (*slot < 0)
                            return 0;
                        my = melee_player[side][1 + c];
                        c = 27;
                        break;
                    }
                    melee_names[side][n] = n;
                    n++;
                }
        }
        if (interface_is_running()) {
            push_draw_origin(ui_button_bar[ui_button_count].x + 1, ui_button_bar[ui_button_count].y + 1);
            draw_picture_id(0x2D);
            pop_draw_origin();
        }
        fleet_slots_redraw_all();
        if (*slot < 0) {
            cx = melee_slot_pos[0].x;
            on_slots = 1;
            cur = 0;
            cy = melee_slot_pos[0].y;
            flash = 0;
            t = get_ticks();
        } else {
            on_slots = 0;
            cur = -1;
        }
    }
    set_cursor_arrow();
    ui_tooltip_reset();
    if (*slot < 0) {
        melee_play_battle_music();
        do {
            sel = -1;
            ui_get_event(0x7FFF, &ev);
            switch (ev.type) {
            case 1:
                switch (ev.key) {
                case 0x1FF:
                    save_screenshot_pcx();
                    break;
                case 0x1B:
                    sel = ui_button_count;
                    break;
                case 0xD:
                    if (on_slots) {
                        sel = ui_button_count + 1;
                        mx = melee_slot_pos[cur].x;
                        my = melee_slot_pos[cur].y;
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
                        cx = (melee_slot_pos[cur].x + melee_slot_pos[old].x) / 2;
                        cy = (melee_slot_pos[cur].y + melee_slot_pos[old].y) / 2;
                        if (flash) {
                            flash = 0;
                            fleet_draw_ship_slot(1, -1, melee_names[melee_edit_side][old], old);
                        }
                    } else if (ev.key == 0x148) {
                        if (--melee_catalogue_hilite < ui_button_count)
                            melee_catalogue_hilite = ui_button_count;
                    } else if (ev.key == 0x150) {
                        if (++melee_catalogue_hilite > ui_button_count)
                            melee_catalogue_hilite = ui_button_count;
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
                            ui_tooltip_erase();
                            on_slots = 1;
                            t = -1;
                            flash = 0;
                            ui_widget_draw_label(ui_button_count, 0x1E);
                            ui_tooltip_set_hover();
                        }
                    } else {
                        old2 = cur;
                        cur = fleet_slot_find_nearest(old2, melee_slot_pos[old2].x, cy, ev.key == 0x14D ? 1 : -1, 0);
                        if (cur < 0) {
                            if (flash)
                                fleet_draw_ship_slot(1, -1, melee_names[melee_edit_side][old2], old2);
                            ui_tooltip_erase();
                            ui_widget_draw_label(ui_button_count, 0xC);
                            on_slots = 0;
                            cur = -1;
                            flash = 0;
                            melee_catalogue_hilite = ui_button_count;
                            ui_tooltip_set_hover();
                        } else {
                            cx = (melee_slot_pos[cur].x + melee_slot_pos[old2].x) / 2;
                            cy = (melee_slot_pos[cur].y + melee_slot_pos[old2].y) / 2;
                            if (flash) {
                                flash = 0;
                                fleet_draw_ship_slot(1, -1, melee_names[melee_edit_side][old2], old2);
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
                            ui_tooltip_erase();
                            on_slots = 1;
                            flash = 0;
                            ui_widget_draw_label(ui_button_count, 0x1E);
                            ui_tooltip_set_hover();
                            t = -1;
                        }
                    } else {
                        old3 = cur;
                        cur = fleet_slot_find_nearest(old3, melee_slot_pos[old3].x, melee_slot_pos[old3].y,
                                                      ev.key == 0x149 || ev.key == 0x151 ? 1 : -1,
                                                      ev.key == 0x14F || ev.key == 0x151 ? 1 : -1);
                        if (cur < 0) {
                            cur = fleet_slot_find_nearest(old3,
                                ev.key == 0x14F || ev.key == 0x147 ? melee_slot_pos[old3].x + 0x90 : melee_slot_pos[old3].x - 0x90,
                                ev.key == 0x14F || ev.key == 0x151 ? melee_slot_pos[old3].y - 400 : melee_slot_pos[old3].y + 400,
                                ev.key == 0x149 || ev.key == 0x151 ? 1 : -1,
                                ev.key == 0x14F || ev.key == 0x151 ? 1 : -1);
                            if (cur < 0)
                                cur = old3;
                        }
                        if (cur == old3) {
                            if (flash)
                                fleet_draw_ship_slot(1, -1, melee_names[melee_edit_side][old3], old3);
                            ui_tooltip_erase();
                            ui_widget_draw_label(ui_button_count, 0xC);
                            on_slots = 0;
                            cur = -1;
                            flash = 0;
                            melee_catalogue_hilite = ui_button_count;
                            ui_tooltip_set_hover();
                        } else {
                            cx = (melee_slot_pos[cur].x + melee_slot_pos[old3].x) / 2;
                            cy = (melee_slot_pos[cur].y + melee_slot_pos[old3].y) / 2;
                            if (flash) {
                                flash = 0;
                                fleet_draw_ship_slot(1, -1, melee_names[melee_edit_side][old3], old3);
                            }
                        }
                    }
                    break;
                }
                break;
            case 2:
                mx = ev.x;
                my = ev.y;
                tooltip_hover = -1;
                for (i = ui_button_count; i <= ui_button_count; i++)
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
                for (i = ui_button_count; i <= ui_button_count; i++)
                    if (mx >= ui_button_bar[i].x && mx <= ui_button_bar[i].x + ui_button_bar[i].w &&
                        my >= ui_button_bar[i].y && my <= ui_button_bar[i].y + ui_button_bar[i].h) {
                        sel = i;
                        break;
                    }
                if (mx < 0x256)
                    sel = ui_button_count + 1;
                break;
            }
            ui_tooltip_draw();
            if (sel >= 0) {
                ui_tooltip_erase();
                if (sel > ui_button_count) {
                    *slot = fleet_ship_slot_grab(mx, my, *slot, 0, 0);
                    if (*slot >= 0)
                        *done = 1;
                } else if (ui_button_bar[sel].enabled) {
                    ui_widget_highlight(sel, prev);
                    melee_catalogue_hilite = sel;
                    prev = sel;
                    if (!ui_widget_run_button(sel, 0, ev.type == 4))
                        sel = -1;
                    *done = 1;
                }
            } else if (melee_catalogue_hilite != prev) {
                ui_tooltip_erase();
                ui_widget_highlight(melee_catalogue_hilite, prev);
                prev = melee_catalogue_hilite;
            } else if (on_slots && get_ticks() >= t + (flash ? 0x19 : 100)) {
                fleet_draw_ship_slot(1, flash ? -1 : 0x12, melee_names[melee_edit_side][cur], cur);
                flash = !flash;
                t = get_ticks();
            }
        } while (sel != ui_button_count && !*done);
    } else {
        if (*slot < 25) {
            *slot = fleet_ship_slot_grab(mx, my, *slot, 0, 0);
            if (*slot < 0)
                goto end;
        } else if (*slot == 30) {
            if (!interface_is_running()) {
                draw_begin();
                push_draw_origin(0xBF, 0x90);
                draw_picture_id(0x30);
                pop_draw_origin();
                push_draw_origin(0xAC, 0x63);
                draw_picture_id((melee_edit_side != 0) + 0x2E);
                pop_draw_origin();
                draw_end();
                t = get_ticks();
                while (get_ticks() < t + 10000 && !poll_event())
                    ;
                mouse_wait_release();
                poll_input_event();
            }
        } else {
            draw_begin();
            melee_message_banner(1, dat_0a9118);
            draw_end();
            *slot = net_recv_msg();
            if (*slot >= 0 && *slot < 25 && melee_names[melee_edit_side][*slot] >= 0) {
                draw_begin();
                set_clip_rect(0, 0, 0x255, 0x1DF);
                set_color(0);
                fill_rect(2, 0, 0, 0x255, 0x1DF);
                melee_draw_starfield(0x19);
                fleet_slots_redraw_all();
                reset_clip_rect();
                draw_end();
                *slot = fleet_ship_slot_grab(mx, my, *slot, 0, 0);
            }
        }
        *done = 1;
    }
end:
    if ((melee_device[0] != -1 || melee_device[1] != -1) && (*slot != 30 || !interface_is_running()))
        mouse_wait_release();
    hide_mouse_cursor();
    if (sel == ui_button_count)
        *slot = -1;
    ui_tooltip_erase();
    return *done;
}
