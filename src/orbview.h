/* The orbit view, SC3.EXE 0x1B340-0x1C29F: declarations shared by orbview.c, orbcargo.c and
   wip/orbviwip.c. */
#ifndef ORBVIEW_H
#define ORBVIEW_H

#pragma pack(1)
struct sprite {
    char pad[0x1E];
};
struct widget2 {
    int x1, y1, x2, y2;
};
struct object {
    short owner;                    /* +0x00: -1 = the player's */
    unsigned pic;                   /* +0x02 */
    short kind;                     /* +0x06: 1 cargo, 2 crew */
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
};
struct digsite {
    short planet;
    short x, y;                     /* +0x02 */
    char pad6[5];
    unsigned short flags;           /* +0x0B */
};
struct race {
    char pad[2];
    char f2;                        /* +0x02 */
};
struct fleet {
    char pad[0x22];
    char f22;                       /* +0x22 */
};
struct ship {
    signed char type;
    signed char crew;               /* +0x01 */
};
#pragma pack()

#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern short orbit_planet;
extern short orbit_selected;
extern short orbit_cargo_scroll, orbit_cargo_max;
extern int orbit_text_ctx;
extern char *orbit_dig_tip, *orbit_colony_tip;
extern int orbit_slot_fleet[2][17];
extern struct ship *orbit_slot_ship[2][17];
extern short orbit_cargo_items[14];
extern short orbit_slot_object[2][17];
extern short orbit_top_items[3];
extern struct sprite orbit_panel_save;
extern short orbit_crew_items[17];
extern char dat_0b0db4[], dat_0b0e4c[], dat_0b1644[], dat_0b16a0[], dat_0b16c8[];

void draw_begin(void);
void draw_end(void);
struct sprite *get_cached_picture(unsigned id, unsigned count);
void draw_sprite(struct sprite *s);
void draw_sprite_at(struct sprite *s, int x, int y);
struct sprite sprite_init(void);
void sprite_free(struct sprite *s);
int capture_rect(struct sprite *s, int x1, int y1, int x2, int y2);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
void gui_draw_all(void);
void gui_shutdown(void);
int push_text_context(int x1, int y1, int x2, int y2);
void pop_text_context(int ctx);
void set_text_context(int ctx, int font, int fg, int bg);
int text_context_select(int n);
void widget1_add_n(void *w, int n);
void widget1_set_flags(int w, int f, int on);
void widget2_add_n(void *w, int n);
void widget3_add_n(void *w, int n);
void widget4_add_n(void *w, int n);
struct widget2 *widget2_ptr_checked(int n);
void widget2_set_flags(int n, unsigned short f, char on);
void widget2_set_tip(int n, char *tip);
void widget2_set_picture(int n, unsigned pic);
void slider_set_max(int n, int max);
int slider_get_value(int n);
char system_is_navigable(void);
char colony_is_player_active(void);
struct colony *colony_find(short planet);
char colony_has_facility(short planet);
short digsite_find_by_planet(short planet);
struct digsite *digsite_get(short n);
char digsite_test_flag(short n, unsigned short flag);
struct object *object_get(signed char o);
int object_capacity(void);
signed char res_of_object(signed char k);
signed char object_kind_of_res(signed char k);
struct race *race_get(signed char r);
struct ship *fleet_find_ship_type3(void);
struct fleet *fleet_get(int n);
struct ship *fleet_ship_next(int fleet, struct ship *prev);
int fleet_find_next_by_planet(short planet, int i);
unsigned race_colony_icon(signed char race);
unsigned orbit_object_count(int fleet, int o);
void plasma_map_alloc(void);
void plasma_map_free(void);
void plasma_map_build_palette(void);
void orbit_draw_planet_surface(void);
void orbit_draw_planet_tooltip(void);
void orbit_draw_resource_counters(void);
void orbit_draw_crew_counters(void);
void orbit_draw_ship_counters(void);
void orbit_draw_colony_dig(void);

void orbit_view_redraw(void);
void orbit_view_close(void);
void orbit_view_free_panel(void);
void orbit_view_open(void);
int orbit_view_build_widgets(void);
void orbit_view_build_lists(void);
void orbit_view_scroll_cargo(void);
void orbit_view_refresh_crew_items(void);
void orbit_view_refresh_ship_slots(void);
void orbit_view_refresh_colony_markers(void);
void orbit_view_apply_cargo_scroll(void);
void orbit_view_set_cargo_offset(short n);

#endif
