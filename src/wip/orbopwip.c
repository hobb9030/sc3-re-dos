/* The orbit view, SC3.EXE 0x1C740-0x1DD1F without orbit_transfer_click, orbit_action_click,
   orbit_open_create_dig and orbit_open_ship_crew:
   orbit_open_starbase_upgrades (0x1C740: the upgrades the starbase can make for the ships in the
   slots, up to 10 rows with a scroll bar beyond) - matches;
   orbit_object_menu (0x1CA90: the pop-up menu of the up to 4 verbs of a cargo object; a verb
   called with 0 gives its label, '!' first = disabled, called with 1 runs it) - draft: the index
   of orbit_cargo_items is folded into the displacement here (sub eax,3 in the original), stack
   slots of the flags, registers of the mouse-move case;
   orbit_open_create_colony (0x1CF40: a new colony at the marker, one crew moved at once) -
   draft: registers (the original keeps the colony in ebx and edx);
   orbit_open_crew_transfer_race (0x1D310: the crew of the selected race shared between its
   colony, its dig site and the ships in the slots, up to 8 rows) - draft: stack slots (the
   original frame is 0x30, here 0x34) and registers;
   orbit_open_site_transfer (0x1DA50: the crew/RU dialog of the colony (widget 0x44) or of the dig site
   clicked on the surface) - draft: the original converts c->race / ds->race and the result of
   object_of_kind twice (movsx eax,al twice, nowhere else in the game), the rest is registers.
   Rewrite round, 24.11: orbit_open_site_transfer 21 -> 16: the race and the object kind go
   through an int local (`k = c->race; k = object_of_kind(k); o = object_get(k);`) - that gives
   the double movsx, but k lands in ecx where the original uses eax only; left: that and
   count/ru in esi/edi swapped. Tried: casts (int)/(short)/(char)/enum on the arguments (folded,
   no effect), assignments inside the call arguments, a short k, reusing count/ru/max/mat as k
   (worse), declaration orders. orbit_open_create_colony 17 -> 15: `max = value = ++c->pop;
   mat = c->material; max += o->count;`; left: max/mat registers and the `xor ebx,ebx` before
   widget2_set_flags (the original knows ebx is 0 on both failing paths). Tried: 6 orders of the
   pop/count/material statements.
   Rewrite round 3, 24.11, orbit_object_menu (104, not changed): the slots of running/redraw/ob
   do not follow their declarations (different weighted counts); 900 random declaration orders
   give 96 at best (not kept); `i = e->n - 3; ob = orbit_cargo_items[i]` (which fixed the same
   folding in orbit_open_create_dig) restores the `sub eax, 3` here too but shifts every slot
   (133). Next: a fresh rewrite from the asm - not done for lack of time.
   Rewrite round, wave 4 (24.11): orbit_open_create_colony 15 -> 5: as orbit_open_create_dig
   (src/orbdig.c): `count = o->count; if (count != 0) {...} else widget2_set_flags(...)` with
   the inner `if (c != 0) {...} else widget2_set_flags(...)` (no goto: removes the extra
   `xor ebx,ebx`), `short value = ++c->pop; count = o->count; mat = c->material; [0].value =
   value; max = value + count; [0].min = 1;` and `max = mat + ru`. Left: the second count and
   mat in ebp/esi where the original has esi/ebx. Tried: 1200 declaration orders, count/mat
   through other locals (slot, n, max), the five statements in 20 orders, permute.py 8 rounds:
   nothing. orbit_open_site_transfer 16 -> 14: `max = mat + ru` (not `max = mat; max += ru`)
   and `max = value + count` in the dig branch. Left: k in ecx (original eax) and count/ru
   swapped (esi/edi). Tried: k declared first/last/in blocks/unsigned/short, `int ru, count`,
   other locals for the dig-branch count, 1200 declaration orders: nothing.
   orbit_open_crew_transfer_race (150): not attempted further in wave 4 - mostly stack slots
   (e at [esp+1Ch] in the original, at [esp] here) and the slot ship loop layout.
   Near round (24.11): orbit_open_create_colony - search.py over declarations x the six
   value/count/mat statements (1200 samples): 5 at best; unsigned/long count, mat, ru: same.
   orbit_open_site_transfer - unsigned/long count or ru, own kk for the dig branch: 14. */
#include "../orbitdlg.h"

#pragma pack(1)
struct ev {
    unsigned type;
    int key;                        /* +0x04 */
    int n;                          /* +0x08: the widget */
    struct point p;                 /* +0x0C */
    int time;                       /* +0x10 */
};

struct mship {
    signed char type;
    signed char crew;               /* +0x01 */
    char f2;
    unsigned char level;            /* +0x03 */
};

struct verbobj {                    /* the record of object_get() with its verbs */
    short owner;
    unsigned pic;                   /* +0x02 */
    short kind;                     /* +0x06 */
    short f8;
    int count;                      /* +0x0A */
    char *tip;                      /* +0x0E */
    signed char *(*verb[4])(int run);      /* +0x12: 0 = the label ('!' first: disabled), 1 = run */
};

struct sprite {                     /* 0x1E bytes */
    char pad[0x1E];
};
#pragma pack()

extern short orbit_crew_items[17];
extern short orbit_cargo_items[14];
extern short orbit_slot_object[2][17];
extern int orbit_slot_fleet[2][17];
extern struct mship *orbit_slot_ship[2][17];
extern short orbit_marker_x, orbit_marker_y;
extern int orbit_text_ctx;
extern int cursor_h;

extern short orbit_upgrade_costs[10];        /* the costs of the upgrades shown */
extern struct gui_group dat_0b1c40;
extern struct w2rec dat_0b1c8c[10];
extern struct w2rec dat_0b1db8[1];
extern struct w3rec dat_0b1dd8[1];
extern struct w5rec dat_0b1e00[40];
extern char dat_0a60a8[];           /* "Status:" */
extern char dat_0a60b0[];           /* "Cost (RUs):" */
extern char dat_0a60bc[];           /* "Available" */

extern signed char menu_object;      /* the object of the open menu, -1 = none */
extern char dat_0a5fa0[];           /* "" */

extern struct gui_group dat_0b2350;
extern struct w2rec dat_0b239c[6];
extern struct w3rec dat_0b2450[2];
extern struct w5rec dat_0b249c[6];

extern struct gui_group dat_0b26a0;
extern struct w2rec dat_0b26ec[9];
extern struct w3rec dat_0b27fc[9];
extern struct w5rec dat_0b2954[9];
extern char dat_0a6130[];           /* "Dig Site" */

extern struct gui_group dat_0b2b7c;
extern struct w2rec dat_0b2bc8[6];
extern struct w3rec dat_0b2c7c[2];
extern struct w5rec dat_0b2cc8[6];
extern struct gui_group dat_0b2d94;
extern struct w2rec dat_0b2de0[4];
extern struct w3rec dat_0b2e58[1];
extern struct w5rec dat_0b2e80[4];

char res_object_available(signed char k);
signed char object_kind_of_res(signed char k);
int res_handler(signed char k);
int ru_get(void);
signed char res_of_object(signed char k);
signed char res_dispatch(signed char k, int arg);
unsigned orbit_object_count(int fleet, int o);
struct colony *colony_find(short planet);
struct colony *colony_create(short planet, signed char race, short pop);
void orbit_clear_crew_highlight(void);
void *load_font(int n);
int text_width(char *s);
void draw_text(char *s);
void set_text_pos(int x, int y);
void set_text_colors(int fg, int bg);
void set_draw_origin(short x, short y);
struct sprite sprite_init(void);
void sprite_free(struct sprite *s);
void draw_sprite(struct sprite *s);
int capture_rect(struct sprite *s, int x1, int y1, int x2, int y2);
void draw_begin(void);
void draw_end(void);
short get_draw_depth(void);
void mouse_wait_release(void);
int ui_get_event(int mask, struct ev *e);
int text_context_select(int n);
void text_context_activate(int n);

void orbit_object_menu(struct ev *e)
{
    struct sprite spr;
    struct ev ev;
    char *label[4];
    char enabled[4];
    int x, y;
    int tx;
    int last;
    struct verbobj *obj;
    int n;
    int width;
    int sel;
    signed char ob;
    char redraw;
    char running;
    int i;
    signed char *s;
    int x2, y2;
    int ty;
    int color;
    short h;
    short sx;

    ob = orbit_cargo_items[e->n - 3];
    width = 0;
    menu_object = ob;
    n = 0;
    load_font(1);
    for (i = 0; i < 4; i++) {
        enabled[i] = 1;
        label[i] = dat_0a5fa0;
        obj = (struct verbobj *)object_get(ob);
        if (obj != 0 && obj->verb[i] != 0 && (s = obj->verb[i](0)) != 0) {
            if (*s == '!') {
                label[i] = (char *)s + 1;
                enabled[i] = 0;
            } else {
                label[i] = (char *)s;
                enabled[i] = 1;
            }
            width = text_width(label[i]) + 1 < width ? width : text_width(label[i]) + 1;
            n++;
        }
    }
    draw_end();
    if (n != 0) {
        running = 1;
        redraw = 1;
        sel = 0;
        x = e->p.x - cursor_h / 2;
        y = e->p.y - cursor_h / 2;
        x2 = x + width + cursor_h;
        y2 = n * cursor_h + y + cursor_h;
        if (x2 > 0x27F) {
            x -= x2 - 0x27F;
            x2 = 0x27F;
        }
        if (x < 0) {
            x2 -= x;
            x = 0;
        }
        if (y2 > 0x1DF) {
            y -= y2 - 0x1DF;
            y2 = 0x1DF;
        }
        if (y < 0) {
            y2 -= y;
            y = 0;
        }
        set_draw_origin(0, 0);
        spr = sprite_init();
        capture_rect(&spr, x, y, x2, y2);
        if (running) {
            last = n - 1;
            do {
                if (redraw) {
                    draw_begin();
                    for (i = 0; i < n; i++) {
                        if (*label[i] != 0) {
                            if (i == sel) {
                                if (enabled[sel])
                                    color = 0xE;
                                else
                                    color = 7;
                            } else if (enabled[i])
                                color = 0xF;
                            else
                                color = 7;
                            tx = x + cursor_h / 2;
                            ty = cursor_h * i + y + cursor_h / 2;
                            set_text_pos((short)tx + 1, (short)ty + 1);
                            set_text_colors(0, -1);
                            draw_text(label[i]);
                            set_text_pos((short)tx, (short)ty);
                            set_text_colors(color, -1);
                            draw_text(label[i]);
                        }
                    }
                    draw_end();
                    redraw = 0;
                }
                ui_get_event(0xE, &ev);
                switch (ev.type) {
                case 2:
                    h = cursor_h / 2;
                    ty = y + h;
                    sx = x + h;
                    if (sx > ev.p.x || sx + width < ev.p.x)
                        i = -1;
                    else {
                        i = (ev.p.y - (short)ty) / cursor_h;
                        if (i < 0 || i > last)
                            i = -1;
                    }
                    if (i != sel) {
                        sel = i;
                        redraw = 1;
                    }
                    break;
                case 4:
                    mouse_wait_release();
                    draw_sprite(&spr);
                    sprite_free(&spr);
                    if (ev.key == 1 && sel != -1 && enabled[sel]) {
                        text_context_select(orbit_text_ctx);
                        text_context_activate(orbit_text_ctx);
                        obj->verb[sel](1);
                    }
                    running = 0;
                    break;
                }
            } while (running);
        }
    }
    widget2_set_flags(e->n, 4, 0);
    menu_object = -1;
    if (get_draw_depth() == 0)
        draw_begin();
}

void orbit_open_create_colony(struct ev *e)
{
    signed char k;
    signed char ob;
    struct object *o;
    int ru;
    struct colony *c;
    int max;
    int mat;
    int slot;
    short value;
    int count;

    slot = e->n - 0x11;
    k = orbit_crew_items[slot];
    k = res_of_object(k);
    o = object_get(0x1E);
    dat_0b239c[0].tip = o->tip;
    dat_0b239c[0].pic = o->pic;
    ob = object_of_kind(k);
    o = object_get(ob);
    count = o->count;
    if (count != 0) {
        dat_0b239c[1].tip = o->tip;
        dat_0b239c[1].pic = o->pic;
        dat_0b249c[1].value = &o->count;
        dat_0b239c[4].tip = o->tip;
        dat_0b239c[4].pic = o->pic;
        o = object_get(0x47);
        ru = o->count;
        dat_0b239c[2].tip = o->tip;
        dat_0b239c[2].pic = o->pic;
        dat_0b249c[2].value = &o->count;
        dat_0b239c[5].tip = o->tip;
        dat_0b239c[5].pic = o->pic;
        c = colony_create(orbit_planet, k, 0);
        if (c != 0) {
            orbit_clear_crew_highlight();
            c->side = 0;
            c->x = (orbit_marker_x < 0x11 ? 0x11 : orbit_marker_x) < 0x244
                ? (orbit_marker_x < 0x11 ? 0x11 : orbit_marker_x) : 0x244;
            c->y = (orbit_marker_y < 0x101 ? 0x101 : orbit_marker_y) < 0x1CF
                ? (orbit_marker_y < 0x101 ? 0x101 : orbit_marker_y) : 0x1CF;
            dat_0b239c[3].tip = orbit_colony_tip;
            dat_0b239c[3].pic = race_colony_icon(c->race);
            dat_0b249c[4].value = &c->pop;
            dat_0b249c[5].value = &c->material;
            o = object_get(ob);
            o->count--;
            value = ++c->pop;
            count = o->count;
            mat = c->material;
            dat_0b2450[0].value = value;
            max = value + count;
            dat_0b2450[0].min = 1;
            dat_0b2450[0].max = colony_apply_rate0(orbit_planet) < max
                ? colony_apply_rate0(orbit_planet) : max;
            dat_0b2450[1].value = mat;
            max = mat + ru;
            dat_0b2450[1].max = colony_apply_rate7(orbit_planet) < max
                ? colony_apply_rate7(orbit_planet) : max;
            gui_group_push(&dat_0b2350, e->p);
            widget2_add_n(dat_0b239c, 6);
            widget3_add_n(dat_0b2450, 2);
            widget5_add_n(dat_0b249c, 6);
            orbit_dialog = 8;
        } else
            widget2_set_flags(e->n, 4, 0);
    } else
        widget2_set_flags(e->n, 4, 0);
    gui_draw_all();
    orbit_selected = e->n;
}

void orbit_open_crew_transfer_race(struct ev *e)
{
    int w;
    struct colony *c;
    short d;
    struct digsite *ds;
    signed char race;
    unsigned col, dig, ships;
    int n;
    unsigned t;
    int r, k;
    signed char ob;
    struct object *o;
    struct mship *s;
    int count;
    int crew;
    int max;

    w = e->n - 0x11;
    c = colony_find(orbit_planet);
    d = digsite_find_by_planet(orbit_planet);
    ds = digsite_get(d);
    ob = orbit_crew_items[w];
    race = res_of_object(ob);
    col = c != 0 && race == c->race && c->side == 0;
    dig = ds != 0 && race == ds->race && ds->pad13 == 0 && digsite_test_flag(d, 2)
        && !digsite_test_flag(d, 1);
    ships = 0;
    if (c->rate[0] == 0)            /* c is not tested for 0 here, as in the original */
        return;
    for (r = 0; r < 2; r++)
        for (k = 0; k < 17; k++) {
            ob = orbit_slot_object[r][k];
            if (res_of_object(ob) == race)
                ships++;
        }
    if (col != 0 || dig != 0 || ships != 0) {
        t = col + dig + ships;
        if (t >= 8)
            t = 8;
        dat_0b26a0.h = t * 0x2A + 0x46;
        o = object_get(object_of_kind(race));
        count = o->count;
        dat_0b26ec[0].tip = o->tip;
        dat_0b26ec[0].pic = o->pic;
        dat_0b2954[0].value = &o->count;
        dat_0b2954[0].flags &= ~1;
        for (n = 0; n < 9; n++)
            dat_0b2954[n].flags = 0x48;  /* overwrites the line above, as in the original */
        n = 1;
        if (col) {
            dat_0b26ec[1].pic = race_colony_icon(c->race);
            dat_0b26ec[1].tip = orbit_colony_tip;
            dat_0b26ec[1].flags &= ~1;
            dat_0b2954[1].value = &c->pop;
            dat_0b2954[1].flags &= ~1;
            crew = c->pop;
            dat_0b27fc[1].min = 1;
            dat_0b27fc[1].value = crew;
            max = crew + count;
            if (colony_apply_rate0(orbit_planet) < max)
                max = colony_apply_rate0(orbit_planet);
            dat_0b27fc[n].max = max;
            dat_0b27fc[n++].flags &= ~1;
        }
        if (dig) {
            dat_0b26ec[n].pic = race_digsite_icon(ds->race);
            dat_0b26ec[n].tip = dat_0a6130;
            dat_0b26ec[n].flags &= ~1;
            dat_0b2954[n].value = &ds->crew;
            dat_0b2954[n].flags &= ~1;
            crew = ds->crew;
            dat_0b27fc[n].min = 1;
            dat_0b27fc[n].value = crew;
            max = count + crew;
            if (digsite_rate_max() < max)
                max = digsite_rate_max();
            dat_0b27fc[n].max = max;
            dat_0b27fc[n++].flags &= ~1;
        }
        for (r = 0; r < 2 && n < 9u; r++) {
            for (k = 0; k < 17 && n < 9u; k++) {
                ob = orbit_slot_object[r][k];
                if (res_of_object(ob) == race) {
                    o = object_get(ob);
                    s = orbit_slot_ship[r][k];
                    dat_0b26ec[n].pic = orbit_object_count(orbit_slot_fleet[r][k], ob);
                    dat_0b26ec[n].tip = o->tip;
                    dat_0b26ec[n].flags &= ~1;
                    dat_0b2954[n].value = &s->crew;
                    dat_0b2954[n].flags &= ~1;
                    dat_0b2954[n].flags = 0x50;  /* overwrites the line above, as in the original */
                    crew = s->crew;
                    max = res_dispatch(s->type, s->level);
                    dat_0b27fc[n].min = 1;
                    dat_0b27fc[n].value = crew;
                    if (max >= count + crew)
                        max = count + crew;
                    dat_0b27fc[n].flags &= ~1;
                    dat_0b27fc[n++].max = max;
                }
            }
        }
        if (col + dig + ships <= 8) {
            dat_0b27fc[0].flags |= 1;
            for (; n < 9u; n++) {
                dat_0b26ec[n].flags |= 1;
                dat_0b27fc[n].flags |= 1;
                dat_0b2954[n].flags |= 1;
            }
        } else {
            dat_0b27fc[0].flags &= ~1;
            dat_0b27fc[0].max = col + dig + ships;
            dat_0b27fc[0].f10 = 8;
            dat_0b27fc[0].min = 0;
            dat_0b27fc[0].value = 0;
        }
        gui_group_push(&dat_0b26a0, e->p);
        widget2_add_n(dat_0b26ec, 9);
        widget3_add_n(dat_0b27fc, 9);
        widget5_add_n(dat_0b2954, 9);
        gui_draw_all();
        orbit_dialog = 5;
        orbit_selected = e->n;
    } else
        widget2_set_flags(e->n, 4, 0);
}

void orbit_open_site_transfer(struct ev *e)
{
    struct colony *c;
    struct digsite *ds;
    struct object *o;
    int count, ru;
    int max;
    int mat;
    int k;

    if (e->n - 0x44 == 0) {
        c = colony_find(orbit_planet);
        if (c->rate[0] == 0)
            return;
        o = object_get(0x1E);
        dat_0b2bc8[0].tip = o->tip;
        dat_0b2bc8[0].pic = o->pic;
        k = c->race;
        k = object_of_kind(k);
        o = object_get(k);
        count = o->count;
        dat_0b2bc8[1].tip = o->tip;
        dat_0b2bc8[1].pic = o->pic;
        dat_0b2cc8[1].value = &o->count;
        dat_0b2bc8[4].tip = o->tip;
        dat_0b2bc8[4].pic = o->pic;
        o = object_get(0x47);
        ru = o->count;
        dat_0b2bc8[2].tip = o->tip;
        dat_0b2bc8[2].pic = o->pic;
        dat_0b2cc8[2].value = &o->count;
        dat_0b2bc8[5].tip = o->tip;
        dat_0b2bc8[5].pic = o->pic;
        dat_0b2bc8[3].tip = orbit_colony_tip;
        dat_0b2bc8[3].pic = race_colony_icon(c->race);
        dat_0b2cc8[4].value = &c->pop;
        dat_0b2cc8[5].value = &c->material;
        mat = c->material;
        dat_0b2c7c[0].value = c->pop;
        max = dat_0b2c7c[0].value;
        dat_0b2c7c[0].min = 1;
        max += count;
        dat_0b2c7c[0].max = colony_apply_rate0(orbit_planet) < max
            ? colony_apply_rate0(orbit_planet) : max;
        dat_0b2c7c[1].value = mat;
        dat_0b2c7c[1].min = 0;
        max = mat + ru;
        dat_0b2c7c[1].max = colony_apply_rate7(orbit_planet) < max
            ? colony_apply_rate7(orbit_planet) : max;
        gui_group_push(&dat_0b2b7c, e->p);
        widget2_add_n(dat_0b2bc8, 6);
        widget3_add_n(dat_0b2c7c, 2);
        widget5_add_n(dat_0b2cc8, 6);
        orbit_dialog = 10;
    } else {
        ds = digsite_get(digsite_find_by_planet(orbit_planet));
        o = object_get(0x1E);
        dat_0b2de0[0].tip = o->tip;
        dat_0b2de0[0].pic = o->pic;
        k = ds->race;
        k = object_of_kind(k);
        o = object_get(k);
        count = o->count;
        dat_0b2de0[1].tip = o->tip;
        dat_0b2de0[1].pic = o->pic;
        dat_0b2e80[1].value = &o->count;
        dat_0b2de0[3].tip = o->tip;
        dat_0b2de0[3].pic = o->pic;
        dat_0b2de0[2].tip = orbit_dig_tip;
        dat_0b2de0[2].pic = race_digsite_icon(ds->race);
        dat_0b2e80[3].value = &ds->crew;
        dat_0b2e58[0].value = ds->crew;
        dat_0b2e58[0].min = 1;
        max = dat_0b2e58[0].value + count;
        dat_0b2e58[0].max = digsite_rate_max() < max ? digsite_rate_max() : max;
        gui_group_push(&dat_0b2d94, e->p);
        widget2_add_n(dat_0b2de0, 4);
        widget3_add_n(dat_0b2e58, 1);
        widget5_add_n(dat_0b2e80, 4);
        orbit_dialog = 11;
    }
    gui_draw_all();
    orbit_selected = e->n;
}
