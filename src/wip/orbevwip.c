/* The orbit view, draft: orbit_view_handle_event (0x194D0, 7792 bytes; its four jump tables lie
   before it, 0x19448-0x194CF). The events of the orbit view (interface mode 3): the mouse moving
   over the planet surface (the suitability of the point under it), a click on the surface (a
   marker for a new dig site next to an unexplored one, or for a new colony), opening and closing
   the view, the refresh events 0x4000 posted by the other orbit functions, and the widgets: the
   OK/cancel of the open dialog (orbit_dialog 1..11), the buttons of the panel (the other
   interface modes, the starbase upgrades), the clicks on the transfer buttons, objects, crew and
   ship slots, and the sliders of the dialogs (cargo scroll, material, crew transfers, upgrades).
   Draft state (regions.py, 24.11): ok 1492 -> 1589, not ok 892 -> 770; frame 0xcc (original
   0xe4, was 0xc0). What helped: separate locals for single cases (the original has per-case
   short d / signed char race, ob slots: 3 word and 5 byte slots): o and x of the surface click,
   n of the panel upgrades, race of slider case 5, crew of the second crew loop, v of the crew
   slider part, all locals of slider case 7 (found by a greedy search over per-case renames,
   build/v/large/ob/greedy.py); an int index local for orbit_crew_items[orbit_selected - 0x11]
   (the original does not fold the -0x11 into the address) and a signed char local for every
   element of orbit_crew_items / orbit_top_items / orbit_slot_object passed to a char parameter
   (the original loads `mov al, [..]; movsx eax, al`, not a fused movsx) - right locally, they
   also cost ~70 elsewhere until the renames. Parked (worse together): own d for slider cases
   3/5/dialog 9, own o/v/c/ds/n/k for every case. Left: the frame (6 dwords short), registers of
   the upgrade loops and of the crew loops (the original keeps j in memory and 0 in esi). */
#include <stdlib.h>

#pragma pack(1)
struct point {
    short x, y;
};
struct ev {
    unsigned type;                  /* 2 mouse moved, 4 click, 0x10 redraw, 0x80 open, 0x100
                                       close, 0x2000 widget, 0x4000 refresh */
    unsigned key;                   /* +0x04: the button, the widget kind or the refresh code */
    int n;                          /* +0x08: the widget */
    struct point p;                 /* +0x0C: the mouse */
};
struct object {
    short owner;
    unsigned pic;                   /* +0x02 */
    short kind;
    short f8;
    int count;                      /* +0x0A */
    char *tip;                      /* +0x0E */
};
struct colony {
    short planet;
    short x, y;                     /* +0x02 */
    unsigned short flags;
    signed char side;               /* +0x08 */
    signed char race;               /* +0x09 */
    char pada[6];
    short pop;                      /* +0x10 */
    int raw;                        /* +0x12 */
    int material;                   /* +0x16 */
};
struct digsite {
    short planet;
    short x, y;                     /* +0x02 */
    char pad6[0xB];
    signed char suit;               /* +0x11 */
    signed char race;               /* +0x12 */
    char pad13;
    short crew;                     /* +0x14 */
};
struct oship {
    signed char type;
    signed char crew;               /* +0x01 */
    signed char progress;           /* +0x02: of the starbase upgrade, 100 = bought */
    unsigned char level;            /* +0x03 */
};
struct w2rec {                      /* widget2 record */
    int x1, y1, x2, y2;
    unsigned short flags;           /* +0x10 */
    char *tip;                      /* +0x12 */
};
struct sprite {
    char pad[0x1E];
};
#pragma pack()

#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern short orbit_planet;
extern short orbit_selected;
extern short orbit_marker_x, orbit_marker_y;
extern int orbit_dialog;
extern int orbit_blink_slot;
extern void (*orbit_drag_callback)(void);
extern int orbit_drag_arg;
extern char (*orbit_hook_a)(void), (*orbit_hook_b)(void);
extern char *orbit_dig_tip, *orbit_colony_tip;
extern short orbit_crew_items[17];
extern short orbit_top_items[3];
extern short orbit_slot_object[2][17];
extern int orbit_slot_fleet[2][17];
extern struct oship *orbit_slot_ship[2][17];
extern struct sprite orbit_panel_save;
extern short orbit_upgrade_costs[];          /* the cost of each starbase upgrade shown */
extern unsigned digsites_started;         /* dig sites started (read by the story) */
extern char dat_0a60a8[];           /* "Status:" */
extern char dat_0a60b0[];           /* "Cost (RUs):" */
extern char dat_0a60bc[];           /* "Available" */
extern char dat_0a60c8[];           /* "Progress (%):" */
extern char dat_0a60d8[];           /* "Upgraded" */

void orbit_blink_crew_highlight(void);
void orbit_clear_crew_highlight(void);
void orbit_drag_clear(void);
void sub_0192b0(void);
void orbit_update_suitability(struct point p);
void orbit_redraw_overlay(void);
void orbit_draw_colony_dig(void);
void orbit_draw_panel_bg(void);
void orbit_draw_planet_surface(void);
void orbit_draw_planet_tooltip(void);
void orbit_draw_resource_counters(void);
void orbit_draw_crew_counters(void);
void orbit_draw_ship_counters(void);
unsigned orbit_object_count(int fleet, int o);
void orbit_transfer_click(struct ev *e);
void orbit_object_menu(struct ev *e);
void orbit_action_click(struct ev *e);
void orbit_open_ship_crew(struct ev *e);
void orbit_open_site_transfer(struct ev *e);
void orbit_view_redraw(void);
void orbit_view_close(void);
void orbit_view_open(void);
void orbit_view_scroll_cargo(void);
void orbit_view_refresh_crew_items(void);
void orbit_view_refresh_ship_slots(void);
void orbit_view_refresh_colony_markers(void);
void orbit_view_apply_cargo_scroll(void);
char planet_is_visited(short n);
void plasma_map_build_palette(void);
int plasma_map_sample(struct point p);
struct object *object_get(signed char o);
signed char object_of_kind(signed char k);
signed char object_kind_of_res(signed char k);
signed char res_of_object(signed char k);
int res_handler(signed char k);
char res_object_available(signed char k);
signed char res_dispatch(signed char k, int arg);
struct colony *colony_find(short planet);
void colony_clear(short planet);
char colony_can_host_object(short planet);
void colony_collect_stored_object(void);
int colony_apply_rate0(short planet);
short digsite_find_by_planet(short planet);
struct digsite *digsite_get(short n);
char digsite_test_flag(short n, unsigned short flag);
void digsite_begin(short n);
int digsite_rate_max(void);
unsigned race_colony_icon(signed char race);
unsigned race_digsite_icon(signed char race);
int race_planet_suitability(signed char r, short planet, int temp);
struct oship *fleet_find_ship_type3(void);
int ru_get(void);
void ru_spend(int n);
void play_sfx(unsigned short sfx, int a, int b);
void queue_schedule_event(void (*fn)(void), int delay);
void ui_post_event(int type, int arg);
void interface_set_mode(int m);
void sprite_free(struct sprite *s);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
int capture_rect(struct sprite *s, int x1, int y1, int x2, int y2);
void sub_015040(int level, int step);
void commit_palette(void);
void gui_group_pop(void);
int gui_group_array_base(int g, char kind);
int gui_group_array_count(int g, char kind);
void widget1_draw_all(void);
void widget1_set_flags(int n, unsigned short f, char on);
void widget1_set_flags_group(int g, int n, unsigned short f, char on);
void widget1_set_frame_group(int g, int n, int frame);
void widget1_set_tip_group(int g, int n, char *tip);
void widget1_set_picture_group(int g, int n, unsigned pic);
struct w2rec *widget2_ptr_checked(int n);
void widget2_set_flags(int n, unsigned short f, char on);
void widget2_set_picture(int n, unsigned pic);
void widget2_set_picture_group(int g, int n, unsigned pic);
void widget2_set_tip_group(int g, int n, char *tip);
char widget3_test_flags_group(int g, int n, unsigned short f);
int slider_get_value(int n);
int slider_get_value_group(int g, int n);
void slider_set_value_group(int g, int n, int v);
void slider_set_max_group(int g, int n, int v);
void label_set_text_group(int g, int n, char *s);
void widget4_draw_all(void);
void widget5_draw_all(void);

/* 0x19430, matches; it goes to src/ only with orbit_view_handle_event: the jump table of that
   function lies right after it. */
void orbit_drag_clear(void)
{
    orbit_drag_callback = 0;
    orbit_drag_arg = -1;
}

void orbit_view_handle_event(struct ev *e)
{
    short x;
    short d;
    int i, j;
    int n, k, rel, base, cnt, total, max, v, sv, scroll, fleet, crew, pop;
    signed char ob, race, so;
    struct object *o;
    struct colony *c;
    struct digsite *ds;
    struct oship *s, *t;
    struct w2rec *w;
    char *p;
    int crew_h2;
    int v_hB;
    struct object *o_cl;
    short x_cl;
    int n_pa;
    signed char race_s5;
    int cnt_794;
    int i_794;
    int j_794;
    int n_794;
    int rel_794;

    orbit_blink_crew_highlight();
    switch (e->type) {
    case 2:
        /* the mouse moved: the suitability of the marker or of the point under the mouse */
        if (orbit_marker_x != 0 || orbit_marker_y != 0) {
            orbit_update_suitability(*(struct point *)&orbit_marker_x);
            return;
        }
        orbit_update_suitability(e->p);
        return;
    case 4:
        /* a click on the planet surface */
        if (e->key == 2) {
            orbit_clear_crew_highlight();
            if (orbit_selected != -1) {
                widget2_set_flags(orbit_selected, 4, 0);
                orbit_selected = -1;
            }
            orbit_redraw_overlay();
            return;
        }
        if (orbit_planet == -1 || planet_is_visited(orbit_planet) || e->key == 0)
            break;
        if (orbit_marker_x != 0 || orbit_marker_y != 0) {
            orbit_clear_crew_highlight();
            orbit_redraw_overlay();
            return;
        }
        x_cl = e->p.x;
        if (x_cl < 0 || x_cl >= 0x255 || e->p.y < 0xF0 || e->p.y >= 0x1E0)
            break;
        o_cl = object_get(0x36);
        d = digsite_find_by_planet(orbit_planet);
        ds = digsite_get(d);
        orbit_redraw_overlay();
        if (o_cl == 0 || o_cl->count == 0)
            break;
        if (ds != 0 && !digsite_test_flag(d, 1) && abs(ds->x - e->p.x) < 0x10
            && abs(ds->y - e->p.y) < 0x10) {
            /* next to an unexplored dig site: a marker for a dig */
            if (orbit_hook_b != 0 && !orbit_hook_b())
                break;
            orbit_marker_x = MIN(MAX(0x10, e->p.x), 0x245);
            orbit_marker_y = MIN(MAX(0x100, e->p.y), 0x1D0);
            orbit_draw_colony_dig();
            sub_0192b0();
            return;
        }
        /* elsewhere, without a colony: a marker for a colony */
        if (colony_find(orbit_planet) != 0)
            break;
        if (orbit_hook_a != 0 && !orbit_hook_a())
            break;
        orbit_marker_x = MIN(MAX(0x10, e->p.x), 0x245);
        orbit_marker_y = MIN(MAX(0x100, e->p.y), 0x1D0);
        orbit_draw_colony_dig();
        sub_0192b0();
        return;
    case 0x4000:
        /* refresh events posted by the orbit functions (only with no dialog open) */
        if (orbit_dialog != 0)
            break;
        switch (e->key) {
        case 1:
        case 2:
        case 3:
            orbit_draw_resource_counters();
            return;
        case 4:
            orbit_view_scroll_cargo();
            return;
        case 7:
            break;
        case 0x11:
            orbit_view_refresh_colony_markers();
            orbit_draw_panel_bg();
            /* fall through */
        case 0x10:
            orbit_draw_colony_dig();
            return;
        case 8:
        case 9:
        case 0x12:
            orbit_view_refresh_ship_slots();
            orbit_draw_ship_counters();
            return;
        case 0x13:
            orbit_view_refresh_crew_items();
            orbit_view_refresh_ship_slots();
            orbit_draw_crew_counters();
            orbit_draw_ship_counters();
            return;
        case 0x14:
        case 0x15:
            /* a new planet: the surface drawn again */
            sprite_free(&orbit_panel_save);
            set_color(0);
            fill_rect(2, 0, 0xF0, 0x255, 0x1E0);
            plasma_map_build_palette();
            orbit_draw_planet_surface();
            capture_rect(&orbit_panel_save, 0, 0xF0, 0x255, 0x1E0);
            sub_015040(0xFF, 0xFF);
            commit_palette();
            orbit_view_refresh_ship_slots();
            orbit_view_refresh_colony_markers();
            colony_find(orbit_planet);      /* the result is not used, as in the original */
            if (colony_can_host_object(orbit_planet))
                colony_collect_stored_object();
            orbit_view_redraw();
            widget2_set_flags(0x46, 1, orbit_planet == -1);
            orbit_draw_planet_tooltip();
            return;
        }
        break;
    case 0x10:
        orbit_view_redraw();
        return;
    case 0x20:
        break;
    case 0x2000:
        switch (e->key) {
        case 1:
        case 2:
            /* OK (1) or cancel (2) of the open dialog */
            switch (orbit_dialog) {
            case 1:
                gui_group_pop();
                widget2_set_flags(0, 4, 0);
                orbit_draw_resource_counters();
                orbit_dialog = 0;
                return;
            case 3:
                gui_group_pop();
                widget2_set_flags(2, 4, 0);
                orbit_draw_crew_counters();
                orbit_dialog = 0;
                return;
            case 5:
                gui_group_pop();
                widget2_set_flags(orbit_selected, 4, 0);
                orbit_draw_crew_counters();
                orbit_draw_ship_counters();
                orbit_selected = -1;
                orbit_dialog = 0;
                return;
            case 6:
                gui_group_pop();
                widget2_set_flags(orbit_selected, 4, 0);
                orbit_draw_crew_counters();
                orbit_draw_ship_counters();
                orbit_dialog = 0;
                orbit_selected = -1;
                return;
            case 7:
                /* the starbase upgrades: the bought ones are done */
                gui_group_pop();
                widget2_set_flags(orbit_selected, 4, 0);
                orbit_draw_ship_counters();
                for (i = 0; i < 2; i++) {
                    for (j = 0; j < 17; j++) {
                        s = orbit_slot_ship[i][j];
                        if (s->level == 0 && res_object_available(s->type) && s->progress == 100)
                            s->level = 1;
                    }
                }
                orbit_selected = -1;
                orbit_dialog = 0;
                ui_post_event(0x4000, 0x12);
                return;
            case 8:
                /* a new colony */
                c = colony_find(orbit_planet);
                gui_group_pop();
                widget2_set_flags(orbit_selected, 4, 0);
                orbit_selected = -1;
                if (e->key == 1) {
                    play_sfx(0xF19, 1, 0);
                    object_get(0x36)->count -= 1;
                    orbit_draw_resource_counters();
                    orbit_draw_crew_counters();
                    orbit_dialog = 0;
                    w = widget2_ptr_checked(0x44);
                    w->x1 = MIN(MAX(orbit_marker_x - 0x11, 0), 0x232);
                    w->y1 = MIN(MAX(orbit_marker_y - 0x11, 0xF0), 0x1BD);
                    w->x2 = w->x1 + 0x23;
                    w->y2 = w->y1 + 0x23;
                    w->tip = orbit_colony_tip;
                    widget2_set_picture(0x44, race_colony_icon(c->race));
                    widget2_set_flags(0x44, 1, 0);
                    widget1_set_flags(3, 2, 0);
                } else {
                    /* cancelled: the crew and the material go back */
                    c = colony_find(orbit_planet);
                    ob = orbit_top_items[1];
                    object_get(ob)->count += c->pop;
                    object_get(0x47)->count += c->material;
                    colony_clear(orbit_planet);
                }
                orbit_redraw_overlay();
                orbit_draw_planet_tooltip();
                return;
            case 9:
                /* a new dig site */
                d = digsite_find_by_planet(orbit_planet);
                ds = digsite_get(d);
                k = orbit_selected - 0x11;
                ob = orbit_crew_items[k];
                race = res_of_object(ob);
                gui_group_pop();
                widget2_set_flags(orbit_selected, 4, 0);
                orbit_selected = -1;
                if (e->key == 1) {
                    digsites_started++;
                    if (orbit_drag_callback != 0)
                        queue_schedule_event(orbit_drag_callback, orbit_drag_arg);
                    play_sfx(0xF19, 1, 0);
                    o = object_get(0x36);
                    o->count--;
                    orbit_draw_resource_counters();
                    orbit_draw_crew_counters();
                    orbit_dialog = 0;
                    ds->race = race;
                    ds->suit = race_planet_suitability(race, orbit_planet,
                                   plasma_map_sample(*(struct point *)&orbit_marker_x));
                    digsite_begin(d);
                    w = widget2_ptr_checked(0x45);
                    w->x1 = MIN(MAX(orbit_marker_x - 0x11, 0), 0x232);
                    w->y1 = MIN(MAX(orbit_marker_y - 0x11, 0xF0), 0x1BD);
                    w->x2 = w->x1 + 0x23;
                    w->y2 = w->y1 + 0x23;
                    w->tip = orbit_dig_tip;
                    widget2_set_flags(0x45, 1, 0);
                    widget2_set_picture(0x45, race_digsite_icon(ds->race));
                } else {
                    ob = orbit_top_items[1];
                    object_get(ob)->count += ds->crew;
                    ds->crew = 0;
                }
                orbit_redraw_overlay();
                orbit_drag_clear();
                orbit_draw_planet_tooltip();
                return;
            case 10:
                gui_group_pop();
                widget2_set_flags(orbit_selected, 4, 0);
                orbit_draw_resource_counters();
                orbit_draw_crew_counters();
                orbit_dialog = 0;
                orbit_selected = -1;
                orbit_update_suitability(e->p);
                widget4_draw_all();
                return;
            case 11:
                gui_group_pop();
                widget2_set_flags(orbit_selected, 4, 0);
                orbit_draw_resource_counters();
                orbit_draw_crew_counters();
                orbit_selected = -1;
                orbit_dialog = 0;
                orbit_update_suitability(e->p);
                widget4_draw_all();
                return;
            }
            break;
        case 3:
            /* the buttons of the panel */
            orbit_redraw_overlay();
            switch (e->n) {
            case 0:
                interface_set_mode(1);
                return;
            case 1:
                interface_set_mode(2);
                return;
            case 2:
                break;
            case 3:
                interface_set_mode(4);
                return;
            case 4:
                interface_set_mode(6);
                return;
            default:
                /* a starbase upgrade bought or sold */
                n_pa = e->n - gui_group_array_base(0, 1);
                scroll = 0;
                if (!widget3_test_flags_group(0, 0, 1))
                    scroll = slider_get_value_group(0, 0);
                k = -scroll;
                for (i = 0; i < 2; i++) {
                    for (j = 0; j < 17; j++) {
                        s = orbit_slot_ship[i][j];
                        if (s->level == 0 && res_object_available(s->type)) {
                            if (k == n_pa) {
                                if (s->progress == 100) {
                                    s->progress = 0;
                                    ru_spend(-res_handler(s->type));
                                    orbit_draw_resource_counters();
                                    orbit_upgrade_costs[n_pa] = res_handler(s->type);
                                    widget1_set_frame_group(0, n_pa, 0);
                                    label_set_text_group(0, n_pa * 4, dat_0a60a8);
                                    label_set_text_group(0, n_pa * 4 + 1, dat_0a60b0);
                                    label_set_text_group(0, n_pa * 4 + 2, dat_0a60bc);
                                    p = (char *)&orbit_upgrade_costs[k];
                                } else {
                                    s->progress = 100;
                                    ru_spend(res_handler(s->type));
                                    orbit_draw_resource_counters();
                                    widget1_set_frame_group(0, n_pa, 1);
                                    label_set_text_group(0, n_pa * 4, dat_0a60a8);
                                    label_set_text_group(0, n_pa * 4 + 1, dat_0a60c8);
                                    label_set_text_group(0, n_pa * 4 + 2, dat_0a60d8);
                                    p = (char *)&s->progress;
                                }
                                label_set_text_group(0, n_pa * 4 + 3, p);
                            }
                            k++;
                        }
                    }
                }
                /* the upgrades not bought: disabled when the RU are not enough */
                k = -scroll;
                for (i = 0; i < 2; i++) {
                    for (j = 0; j < 17; j++) {
                        s = orbit_slot_ship[i][j];
                        if (s->level == 0 && res_object_available(s->type)) {
                            if (s->progress == 0)
                                widget1_set_flags_group(0, k, 2, res_handler(s->type) > ru_get());
                            k++;
                        }
                    }
                }
                widget5_draw_all();
                return;
            }
            break;
        case 4:
            /* the buttons of the view (widget2) */
            if (orbit_blink_slot != -1) {
                if (e->n >= 0x11 && e->n < 0x22) {
                    orbit_action_click(e);
                    return;
                }
                widget2_set_flags(e->n, 4, 0);
                return;
            }
            if (e->n >= 0 && e->n < 3) {
                orbit_redraw_overlay();
                orbit_transfer_click(e);
                return;
            }
            if (e->n >= 3 && e->n < 0x11) {
                orbit_redraw_overlay();
                orbit_object_menu(e);
                return;
            }
            if (e->n >= 0x11 && e->n < 0x22) {
                orbit_action_click(e);
                return;
            }
            if (e->n >= 0x22 && e->n < 0x44) {
                orbit_redraw_overlay();
                orbit_open_ship_crew(e);
                return;
            }
            if (e->n >= 0x44 && e->n < 0x46) {
                orbit_open_site_transfer(e);
                return;
            }
            break;
        case 5:
            /* a slider moved */
            switch (orbit_dialog) {
            case 0:
                orbit_view_apply_cargo_scroll();
                return;
            case 1:
                /* material between the colony and the ship */
                o = object_get(0x47);
                c = colony_find(orbit_planet);
                v = c->material - slider_get_value(e->n);
                c->material -= v;
                o->count += v;
                widget5_draw_all();
                return;
            case 3:
                /* crew between the colony or the dig site and the ship */
                rel = e->n - gui_group_array_base(0, 3);
                k = 0;
                d = digsite_find_by_planet(orbit_planet);
                race = -1;
                ds = digsite_get(d);
                ob = -1;
                c = colony_find(orbit_planet);
                if (c != 0 && c->side == 0) {
                    if (k == rel) {
                        v = c->pop - slider_get_value(e->n);
                        race = c->race;
                        ob = object_of_kind(race);
                        o = object_get(ob);
                        c->pop -= v;
                        o->count += v;
                    }
                    k++;
                }
                if (ds != 0 && digsite_test_flag(d, 2) && !digsite_test_flag(d, 1) && k == rel) {
                    v = ds->crew - slider_get_value(e->n);
                    race = ds->race;
                    ob = object_of_kind(race);
                    o = object_get(ob);
                    ds->crew -= v;
                    o->count += v;
                }
                total = object_get(ob)->count;
                k = 0;
                if (c != 0) {
                    if (c->race == race && c->side == 0) {
                        pop = c->pop;
                        slider_set_value_group(0, k, pop);
                        max = pop + total;
                        if (colony_apply_rate0(orbit_planet) < max)
                            max = colony_apply_rate0(orbit_planet);
                        slider_set_max_group(0, k, max);
                    }
                    k++;
                }
                if (ds != 0 && digsite_test_flag(d, 2) && !digsite_test_flag(d, 1)
                    && race == ds->race) {
                    crew = ds->crew;
                    slider_set_value_group(0, k, crew);
                    max = total + crew;
                    if (digsite_rate_max() < max)
                        max = digsite_rate_max();
                    slider_set_max_group(0, k, max);
                }
                widget5_draw_all();
                return;
            case 5:
                /* crew of one race_s5 between the colony, the dig site and the ships; slider 0
                   scrolls the rows */
                k = orbit_selected - 0x11;
                ob = orbit_crew_items[k];
                race_s5 = res_of_object(ob);
                total = object_get(ob)->count;
                base = gui_group_array_base(0, 3);
                cnt = gui_group_array_count(0, 3);
                rel = e->n - base;
                c = colony_find(orbit_planet);
                d = digsite_find_by_planet(orbit_planet);
                ds = digsite_get(d);
                if (rel == 0) {
                    /* scrolled: the rows filled again */
                    n = 1 - slider_get_value_group(0, rel);
                    if (c != 0 && race_s5 == c->race && c->side == 0) {
                        if (n >= 1 && n < cnt) {
                            pop = c->pop;
                            max = colony_apply_rate0(orbit_planet);
                            widget2_set_picture_group(0, n, race_colony_icon(c->race));
                            widget2_set_tip_group(0, n, orbit_colony_tip);
                            label_set_text_group(0, n, (char *)&c->pop);
                            slider_set_value_group(0, n, pop);
                            if (max >= total + pop)
                                max = total + pop;
                            slider_set_max_group(0, n, max);
                        }
                        n++;
                    }
                    if (ds != 0 && ds->race == race_s5 && digsite_test_flag(d, 2)
                        && !digsite_test_flag(d, 1)) {
                        if (n >= 1 && n < cnt) {
                            crew = ds->crew;
                            max = digsite_rate_max();
                            widget2_set_picture_group(0, n, race_digsite_icon(ds->race));
                            widget2_set_tip_group(0, n, orbit_dig_tip);
                            label_set_text_group(0, n, (char *)&ds->crew);
                            slider_set_value_group(0, n, crew);
                            v = total + crew;
                            if (max < v)
                                v = max;
                            slider_set_max_group(0, n, v);
                        }
                        n++;
                    }
                    for (i = 0; i < 2; i++) {
                        for (j = 0; j < 17; j++) {
                            so = orbit_slot_object[i][j];
                            if (res_of_object(so) == race_s5) {
                                if (n >= 1 && n < cnt) {
                                    s = orbit_slot_ship[i][j];
                                    crew = s->crew;
                                    fleet = orbit_slot_fleet[i][j];
                                    t = fleet_find_ship_type3();
                                    if (s == t)
                                        max = res_dispatch(3, t->level);
                                    else
                                        max = res_dispatch(race_s5, s->level);
                                    so = orbit_slot_object[i][j];
                                    o = object_get(so);
                                    widget2_set_picture_group(0, n,
                                        orbit_object_count(fleet, so));
                                    widget2_set_tip_group(0, n, o->tip);
                                    label_set_text_group(0, n, (char *)&s->crew);
                                    slider_set_value_group(0, n, crew);
                                    v = crew + total;
                                    if (v > max)
                                        v = max;
                                    slider_set_max_group(0, n, v);
                                }
                                n++;
                            }
                        }
                    }
                    /* no widget5_draw_all() here, as in the original */
                    return;
                }
                /* a crew slider: the crew moved, then the maximums of all rows */
                sv = slider_get_value_group(0, 0);
                n = 1 - sv;
                if (c != 0 && race_s5 == c->race && c->side == 0) {
                    if (n == rel) {
                        v_hB = c->pop - slider_get_value(e->n);
                        o = object_get(ob);
                        c->pop -= v_hB;
                        o->count += v_hB;
                    }
                    n++;
                }
                if (ds != 0 && race_s5 == ds->race && digsite_test_flag(d, 2)
                    && !digsite_test_flag(d, 1)) {
                    if (n == rel) {
                        v_hB = ds->crew - slider_get_value(e->n);
                        o = object_get(ob);
                        ds->crew = ds->crew - v_hB;
                        o->count += v_hB;
                    }
                    n++;
                }
                for (i = 0; i < 2 && n <= rel; i++) {
                    for (j = 0; j < 17 && n <= rel; j++) {
                        so = orbit_slot_object[i][j];
                        if (res_of_object(so) == race_s5) {
                            if (n == rel) {
                                s = orbit_slot_ship[i][j];
                                crew_h2 = s->crew;
                                v_hB = crew_h2 - slider_get_value(e->n);
                                o = object_get(ob);
                                s->crew -= (signed char)v_hB;
                                o->count += v_hB;
                            }
                            n++;
                        }
                    }
                }
                total = object_get(ob)->count;
                n = 1 - sv;
                if (c != 0 && c->race == race_s5 && c->side == 0) {
                    if (n >= 1 && n < cnt) {
                        pop = c->pop;
                        slider_set_value_group(0, n, pop);
                        max = pop + total;
                        if (colony_apply_rate0(orbit_planet) < max)
                            max = colony_apply_rate0(orbit_planet);
                        slider_set_max_group(0, n, max);
                    }
                    n++;
                }
                if (ds != 0 && race_s5 == ds->race && digsite_test_flag(d, 2)
                    && !digsite_test_flag(d, 1)) {
                    if (n >= 1 && n < cnt) {
                        crew_h2 = ds->crew;
                        slider_set_value_group(0, n, crew_h2);
                        max = crew_h2 + total;
                        if (digsite_rate_max() < max)
                            max = digsite_rate_max();
                        slider_set_max_group(0, n, max);
                    }
                    n++;
                }
                /* the outer loop compares with base + cnt, not cnt: as in the original */
                for (i = 0; i < 2 && n < base + cnt; i++) {
                    for (j = 0; j < 17 && n < cnt; j++) {
                        so = orbit_slot_object[i][j];
                        if (res_of_object(so) == race_s5) {
                            if (n >= 1 && n < cnt) {
                                s = orbit_slot_ship[i][j];
                                crew = s->crew;
                                t = fleet_find_ship_type3();
                                if (s == t)
                                    max = res_dispatch(3, t->level);
                                else
                                    max = res_dispatch(race_s5, s->level);
                                slider_set_value_group(0, n, crew);
                                v_hB = total + crew;
                                if (max < v_hB)
                                    v_hB = max;
                                slider_set_max_group(0, n, v_hB);
                            }
                            n++;
                        }
                    }
                }
                widget5_draw_all();
                return;
            case 7:
                /* the starbase upgrades scrolled */
                rel_794 = e->n - gui_group_array_base(0, 3);
                cnt_794 = gui_group_array_count(0, 1);
                n_794 = -slider_get_value_group(0, rel_794);
                for (i_794 = 0; i_794 < 2 && n_794 < cnt_794; i_794++) {
                    for (j_794 = 0; j_794 < 17 && n_794 < cnt_794; j_794++) {
                        s = orbit_slot_ship[i_794][j_794];
                        if (s->level == 0 && res_object_available(s->type)) {
                            if (n_794 >= 0 && n_794 < cnt_794) {
                                o = object_get(object_kind_of_res(s->type));
                                widget1_set_tip_group(0, n_794, o->tip);
                                widget1_set_picture_group(0, n_794, o->pic);
                                if (s->progress < 100) {
                                    orbit_upgrade_costs[n_794] = res_handler(s->type);
                                    object_get(0x47);   /* not used, as in the original */
                                    widget1_set_frame_group(0, n_794, 0);
                                    label_set_text_group(0, n_794 * 4, dat_0a60a8);
                                    label_set_text_group(0, n_794 * 4 + 1, dat_0a60b0);
                                    label_set_text_group(0, n_794 * 4 + 2, dat_0a60bc);
                                    p = (char *)&orbit_upgrade_costs[n_794];
                                } else {
                                    widget1_set_frame_group(0, n_794, 1);
                                    label_set_text_group(0, n_794 * 4, dat_0a60a8);
                                    label_set_text_group(0, n_794 * 4 + 1, dat_0a60c8);
                                    label_set_text_group(0, n_794 * 4 + 2, dat_0a60d8);
                                    p = (char *)&s->progress;
                                }
                                label_set_text_group(0, n_794 * 4 + 3, p);
                            }
                            n_794++;
                        }
                    }
                }
                widget1_draw_all();
                widget5_draw_all();
                return;
            case 6:
                /* crew between a ship and its race */
                k = orbit_selected - 0x22;
                s = orbit_slot_ship[k / 17][k % 17];
                ob = object_of_kind(s->type);
                v = s->crew - slider_get_value(e->n);
                o = object_get(ob);
                s->crew -= v;
                o->count += v;
                widget5_draw_all();
                return;
            case 8:
                /* a new colony: crew or material */
                n = e->n;
                if (n == gui_group_array_base(0, 3)) {
                    k = orbit_selected - 0x11;
                    c = colony_find(orbit_planet);
                    o = object_get(orbit_crew_items[k]);
                    v = c->pop - slider_get_value(n);
                    c->pop = c->pop - v;
                    o->count += v;
                } else {
                    c = colony_find(orbit_planet);
                    o = object_get(0x47);
                    v = c->material - slider_get_value(n);
                    c->material -= v;
                    o->count += v;
                }
                widget5_draw_all();
                return;
            case 10:
                /* an existing colony: crew or material */
                n = e->n;
                if (n == gui_group_array_base(0, 3)) {
                    c = colony_find(orbit_planet);
                    o = object_get(object_of_kind(c->race));
                    v = c->pop - slider_get_value(n);
                    c->pop -= v;
                    o->count += v;
                } else if (n == gui_group_array_base(0, 3) + 1) {
                    c = colony_find(orbit_planet);
                    o = object_get(0x47);
                    v = c->material - slider_get_value(n);
                    c->material = c->material - v;
                    o->count += v;
                }
                widget5_draw_all();
                return;
            case 9:
                /* a new dig site: crew */
                n = e->n;
                k = orbit_selected - 0x11;
                ob = orbit_crew_items[k];
                o = object_get(ob);
                ds = digsite_get(digsite_find_by_planet(orbit_planet));
                v = ds->crew - slider_get_value(n);
                ds->crew = ds->crew - v;
                o->count += v;
                widget5_draw_all();
                return;
            case 11:
                /* an existing dig site: crew */
                n = e->n;
                ds = digsite_get(digsite_find_by_planet(orbit_planet));
                o = object_get(object_of_kind(ds->race));
                v = ds->crew - slider_get_value(n);
                ds->crew -= v;
                o->count += v;
                widget5_draw_all();
                return;
            }
            break;
        }
        break;
    case 0x80:
        orbit_view_open();
        return;
    case 0x100:
        orbit_view_close();
        return;
    }
}
