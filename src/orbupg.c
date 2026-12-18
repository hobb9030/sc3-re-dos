/* The starbase upgrades dialog of the orbit view, SC3.EXE 0x1C740-0x1CA4F: the ships in the slots
   that the starbase can upgrade, up to 10 rows (icon, status, cost - unaffordable when the cost is
   not below the RUs) with a scroll bar beyond; then dialog 7. */
#include "orbitdlg.h"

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

void orbit_open_starbase_upgrades(struct ev *e)
{
    struct object *o;
    unsigned n;
    int i;
    int r, k;
    struct mship *s;

    o = object_get(0x4A);
    dat_0b1db8[0].tip = o->tip;
    n = 0;
    dat_0b1db8[0].pic = o->pic;
    for (r = 0; r < 2; r++) {
        for (k = 0; k < 17; k++) {
            s = orbit_slot_ship[r][k];
            if (s->level == 0 && res_object_available(s->type)) {
                if (n < 10) {
                    o = object_get(object_kind_of_res(s->type));
                    orbit_upgrade_costs[n] = res_handler(s->type);
                    dat_0b1c8c[n].tip = o->tip;
                    dat_0b1c8c[n].pic = o->pic;
                    dat_0b1c8c[n].flags &= ~1;
                    if (orbit_upgrade_costs[n] < ru_get())
                        dat_0b1c8c[n].flags &= ~2;
                    else
                        dat_0b1c8c[n].flags |= 2;
                    dat_0b1e00[n * 4].value = dat_0a60a8;
                    dat_0b1e00[n * 4].flags &= ~1;
                    dat_0b1e00[n * 4 + 1].value = dat_0a60b0;
                    dat_0b1e00[n * 4 + 1].flags &= ~1;
                    dat_0b1e00[n * 4 + 2].value = dat_0a60bc;
                    dat_0b1e00[n * 4 + 2].flags &= ~1;
                    dat_0b1e00[n * 4 + 3].value = &orbit_upgrade_costs[n];
                    dat_0b1e00[n * 4 + 3].flags &= ~1;
                }
                n++;
            }
        }
    }
    if (n != 0) {
        dat_0b1c40.h = (n - 1) * 0x28 + 0x82;
        if (n <= 10) {
            dat_0b1dd8[0].flags |= 1;
            for (i = n; i < 10u; i++) {
                dat_0b1c8c[i].flags |= 1;
                dat_0b1e00[i * 4].flags |= 1;
                dat_0b1e00[i * 4 + 1].flags |= 1;
                dat_0b1e00[i * 4 + 2].flags |= 1;
                dat_0b1e00[i * 4 + 3].flags |= 1;
            }
        } else {
            dat_0b1dd8[0].flags &= ~1;
            dat_0b1dd8[0].f10 = 10;
            dat_0b1dd8[0].max = n;
            dat_0b1dd8[0].min = 0;
            dat_0b1dd8[0].value = 0;
        }
        e->p.x += 0x69;
        gui_group_push(&dat_0b1c40, e->p);
        widget1_add_n(dat_0b1c8c, 10);
        widget2_add_n(dat_0b1db8, 1);
        widget3_add_n(dat_0b1dd8, 1);
        widget5_add_n(dat_0b1e00, 0x28);
        gui_draw_all();
        orbit_dialog = 7;
        orbit_selected = e->n;
    } else
        widget2_set_flags(e->n, 4, 0);
}
