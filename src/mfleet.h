/* The fleet editor of HyperMelee, SC3.EXE 0x387D0-0x3CE6F: declarations shared by mfleet*.c and
   wip/mfltwip.c. */
#ifndef MFLEET_H
#define MFLEET_H

#include <stdlib.h>

#pragma pack(1)
struct point {
    short x, y;
};
struct melee_class {                /* 0x16 bytes */
    unsigned sprite;                /* +0x00 */
    unsigned icon;                  /* +0x04 */
    char pad8[0xA];
    short available;                /* +0x12 (melee_classes) */
    unsigned short cost;            /* +0x14 */
};
struct mship {                      /* a ship in a roster */
    char type;
    signed char crew;               /* +0x01 */
    char f2;
    char upgraded;                  /* +0x03 */
};
struct ui_widget {                  /* 0x1D bytes */
    int x, y, h, w;                 /* +0x00 */
    char enabled;                   /* +0x10 */
    signed char color;
    signed char hi, lo;
    char f14;
    char *label;                    /* +0x15 */
    unsigned tooltip;               /* +0x19 */
};
struct melee_ship_def {
    short f0;
    unsigned tooltip;               /* +0x02 */
};
#pragma pack()

extern short melee_class_count;
extern unsigned short melee_edit_side;
extern unsigned short melee_catalogue_top[2];
extern struct melee_class melee_class_info[27];
extern struct point melee_slot_pos[25];
extern short melee_catalogue_offset;
extern unsigned short melee_catalogue_buttons;
extern short melee_player[2][28];
extern short melee_names[2][25];
extern unsigned short melee_score[2];
extern unsigned short dat_0c1690[2];
extern struct mship *melee_rosters[2][25];
extern struct melee_ship_def *melee_ship_defs[];
extern struct ui_widget ui_button_bar[];
extern int ui_button_count;
extern int cursor_h;
extern char dat_0a9080[];           /* "r+b" */
extern char dat_0a9084[];           /* "w+b" */
extern char dat_0a9088[];           /* "%4d" */
extern char dat_0a908c[];           /* " U" */
extern char dat_0a9090[];           /* "" */
extern char dat_0a9094[];           /* "%2d%s" */

int open_handle(char *name, char *mode);
int read_handle(int fh, void *buf, int n);
int write_handle(int n, void *buf, int count);
void close_handle(int fh);
void load_chunk_fleet_name(int fh);
void save_chunk_fleet_name(int fh);
void draw_begin(void);
void draw_end(void);
void *get_cached_picture(unsigned id, unsigned count);
void draw_sprite(void *s);
void set_draw_origin(short x, short y);
void push_draw_origin(int x, int y);
void pop_draw_origin(void);
void melee_blit_sprite_scaled(int flash, void *frame, int x, int y, int a, int b);
char interface_is_running(void);
int sprintf(char *buf, char *fmt, ...);
void *load_font(int n);
int set_text_outline_color(int c);
void set_text_colors(int fg, int bg);
void set_text_pos(int x, int y);
int text_width(char *s);
void draw_text(char *s);
void draw_text_shadowed(int color, int x, int y, char *s);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
void delay_ticks(int n);
void mouse_warp(short x, short y);
void play_sfx(unsigned short sfx, int a, int b);
void set_clip_rect(short x1, short y1, short x2, short y2);
void reset_clip_rect(void);
void scroll_rect(short x1, short y1, short x2, short y2, short dx, short dy);
void melee_draw_starfield(short n);
void ui_tooltip_erase(void);
void ui_tooltip_set_hover(void);
int clear_screen(short color);
int draw_picture_id(unsigned id);
void ui_widget_draw(short i, short color);

int fleet_get_current_side(void);
void fleet_load_file(int side, char *name);
void fleet_save_file(int side, char *name);
void fleet_catalogue_draw_hover_row(short n);
void fleet_draw_ship_slot(char redraw, short flash, unsigned short cls, unsigned short slot);
void fleet_slot_flash(unsigned short slot);
void fleet_slots_redraw_all(void);
void fleet_draw_scores(void);
void fleet_roster_add_ship(unsigned short cls);
void fleet_catalogue_draw_rows(unsigned short top);
void fleet_catalogue_update_row_labels(void);
void melee_fleet_screen_redraw(void);
int fleet_slot_find_nearest(short skip, short x, short y, short dx, short dy);

#endif
