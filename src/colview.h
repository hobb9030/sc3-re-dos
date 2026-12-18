/* The colony view (interface mode 4), SC3.EXE 0x182F0-0x191FF: declarations shared by
   colview.c, colview2.c and wip/colvwip.c. */
#ifndef COLVIEW_H
#define COLVIEW_H

#include "colony.h"

#pragma pack(1)
struct ev {
    unsigned type;
    unsigned key;                   /* +0x04 */
    int f8;                         /* +0x08 */
};

struct sprite {                     /* 0x1E bytes */
    char pad[0x1D];
    char f1d;
};

struct facility {                   /* 0x1E bytes */
    unsigned pic;                   /* +0x00: the icon; +1 animated, +2*level-1 by level */
    unsigned pic2;                  /* +0x04: the picture when it is being built */
    char pad8[0x16];
};

struct widget2 {
    int x1, y1, x2, y2;
};

struct slider {                     /* widget3, 0x26 bytes */
    int x1, y, x2, y2;
    char pad10[0x12];
    char *label;                    /* +0x22 */
};

struct object {
    short id;
    int f2;                         /* +0x02 */
    int f6;
    int count;                      /* +0x0A */
};
#pragma pack()

extern char dat_0a5f18[];           /* "%" */
extern char dat_0a5f1c[];           /* "COLONY EFFICIENCY:" */
extern char dat_0a5f30[];           /* "%3d%% OVERALL" */
extern char dat_0a5f40[];           /* "%3d%% FACTORY" */
extern char dat_0a5f50[];           /* "%3d%% RESEARCH" */
extern char dat_0a5f60[];           /* "%3d%% STAR BASE" */
extern char dat_0b09bc[], dat_0b0a54[], dat_0b0b08[], dat_0b0b64[], dat_0b0c60[];
extern char colony_view_dirty;
extern struct colony *colony_view_colony;
extern struct sprite colony_icon_sprites[12];
extern struct sprite colony_number_saves[7];
extern struct facility colony_facilities[12];
extern unsigned char colony_slider_actions[7];
extern unsigned colony_build_none_pics[4];
extern unsigned colony_store_none_pics[4];
extern struct facility facilities_kind0[12], facilities_kind1[12], facilities_kind2[12],
    facilities_kind3[12];
extern unsigned char colony_count_objects[3];
extern int colony_facility_sliders[12];
extern int cursor_w, cursor_h;

void *load_font(int n);
int text_width(char *s);
void draw_text(char *s);
void draw_text_shadowed(int color, int x, int y, char *s);
void set_text_pos(int x, int y);
void set_text_colors(int fg, int bg);
int set_text_outline_color(int c);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
void set_draw_origin(short x, short y);
int sprintf(char *buf, char *fmt, ...);
char *itoa(int value, char *buf, int radix);
struct sprite sprite_init(void);
void sprite_free(struct sprite *s);
void draw_sprite(struct sprite *s);
int capture_rect(struct sprite *s, int x1, int y1, int x2, int y2);
int load_sprite(struct sprite *s, unsigned id);
struct sprite *get_cached_picture(unsigned id, unsigned count);
int read_picture_header(int id);
void sub_015040(int level, int step);
void sub_015170(int x1, int x2, int y1, int y2, int level, int step);
void sub_015210(int x1, int x2, int y1, int y2, int level, int step);
void sub_015b40(int n);
void sub_015b60(int n, int x, int y);
void interface_set_mode(int m);
void gui_draw_all(void);
void gui_shutdown(void);
void widget1_add_n(void *w, int n);
void widget1_set_flags(int w, int f, int on);
void widget2_add_n(void *w, int n);
struct widget2 *widget2_ptr_checked(int n);
void widget2_set_picture(int n, unsigned pic);
void widget3_add_n(void *w, int n);
void widget3_set_flags(int n, unsigned short f, char on);
struct slider *slider_ptr(int n);
int slider_get_value(int n);
void slider_set_value(int n, int v);
void widget4_add_n(void *w, int n);
void bar_set_value(int n, int v);
unsigned char race_get_kind(signed char race);
int res_value(signed char k);
struct object *object_get(signed char o);
int object_value(signed char o);
int object_value_by_compact(signed char k);
char system_is_navigable(void);

void colony_draw_counters(void);
void colony_update_facility_numbers(char capture);
void colony_draw_efficiency_panel(void);
void colony_draw_object_counts(void);
void colony_view_redraw(void);
void colony_update_sliders(void);
void colony_toggle_redraw(void);
void colony_update_facility_icon(int i, unsigned char anim);
void colony_update_facility_slider(int i);
void colony_select_facility(unsigned i);
void colony_load_facility_icons(void);
void colony_view_open(void);
void colony_view_close(void);

#endif
