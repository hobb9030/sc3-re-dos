/* Dialog screen, SC3.EXE 0x56330-0x57FF0: dlgeng.c, dlgclip.c and the draft in
   wip/dlglist.c - portraits, clips, the spoken line and the list of answers. */
#ifndef DLGENG_H
#define DLGENG_H

#include <string.h>

#pragma pack(1)
struct point {
    short x, y;
};

struct sprite {             /* a saved screen rectangle, 0x1E bytes (sprite_init) */
    unsigned short magic;   /* +0x00: 0xA712 */
    int  f2;
    char used;              /* +0x06: holds pixels */
    char f7;
    void *data;             /* +0x08 */
    char buf[17];
    char f1d;
};

struct ui_event {           /* ui_get_event */
    unsigned type;          /* +0x00: 1 key, 2 click, 4 ... */
    short key;              /* +0x04 */
    short f6;
    int  f8;
    struct point pos;       /* +0x0C */
    int  f10;
};

struct race_dialog {        /* race_dialog_table, 0x11 bytes */
    signed char race;
    int  music;
    unsigned short (*topic)(void);
    void (*run)(unsigned short node);
    int  (*voice)(unsigned short node, unsigned short n);
};

struct dialog_portrait {    /* dialog_portrait_table, 7 bytes */
    signed char race;
    short key;
    int   picture;
};

struct dialog_clip {        /* dialog_clip_table, 10 bytes */
    signed char race;
    short from;
    short to;
    unsigned char kind;
    unsigned short clip;
    short chance;
};

struct choice_row {         /* dialog_choice_rows, 10 bytes */
    unsigned short item;
    short top;
    short bottom;
    unsigned char *text;
};
#pragma pack()

extern struct race_dialog race_dialog_table[28];
extern struct dialog_portrait dialog_portrait_table[53];
extern struct dialog_clip dialog_clip_table[557];
extern struct choice_row dialog_choice_rows[16];

extern char dialog_fight, dialog_game_over;
extern short dialog_race_char;
extern char dialog_voice_enabled, dialog_clip_enabled, dialog_text_only;
extern short dialog_portrait_key;
extern char dialog_nested, dialog_nested_fullscreen;
extern int dialog_choice_count;
extern unsigned short dialog_choice_scroll, dialog_choice_last_visible;
extern int dialog_clip_current;
extern void (*dialog_clip_after)(void);
extern void (*dialog_clip_before)(void);
extern int dialog_list_rect[4];
extern unsigned char dialog_saved_palette[0x90];
extern int dialog_text_rect_x1, dialog_text_rect_y1, dialog_text_rect_x2, dialog_text_rect_y2;
extern short dialog_viewport_x, dialog_viewport_y;
extern int dialog_picture;
extern short dialog_text_font;
extern unsigned char palette_lut[768];
extern int cursor_h, cursor_half_w, cursor_half_h;
extern unsigned char q_header[];
extern int q_frame_no;
extern unsigned short dat_0b4854, dat_0b4860;
extern short dat_0b4856;
extern char dat_0b4881;
extern unsigned char dat_0aaf6c[], dat_0aaf78[];

void *read_picture_header(int id);
void *get_cached_picture(int id, int flag);
void commit_palette(void);
void clear_palette(void);
void set_palette_range(unsigned char *rgb, int first, int last);
char interface_is_mode(char mode);
void interface_enter_fullscreen(char full);
void interface_leave_fullscreen(void);
void interface_push(void);
void interface_pop(void);
void race_set_flag(signed char race, int flag, int on);
char race_get_class(signed char race);
void race_set_class(signed char race, int cls);
short race_get_dialog_node(signed char race);
void race_set_dialog_node(signed char race, short node);
short choice_get_portrait(unsigned short node);
int  choice_get_text_id(unsigned short node);
char choice_text_is_quoted(unsigned short node);
char choice_is_selected(unsigned short list, unsigned short item);
char choice_is_asked(unsigned short list, unsigned short item);
unsigned char *choice_get_text(unsigned short list, unsigned short item);
short choice_count(unsigned short list);
char choice_node_exists(unsigned short node);
int  choice_is_valid(unsigned short node, unsigned short n);
void draw_begin(void);
void draw_end(void);
void set_draw_origin(short x, short y);
void draw_sprite(struct sprite *s);
struct sprite sprite_init(void);
void sprite_free(struct sprite *s);
void capture_rect(struct sprite *s, int x1, int y1, int x2, int y2);
void set_viewport(short x, short y);
void play_sfx(unsigned short sfx, int a, int b);
void sub_013cb0(void);
void music_stop(short n);
void music_play_with_trigger(short n, int trigger);
void set_cursor_arrow(void);
void set_cursor_shape3(void);
void game_over_show(short n);
char encounter_is_active(void);
void *encounter_get_fleet(void);
char encounter_run_melee(int a, void *fleet);
char encounter_get_flag(void);
void event_battle_challenge(signed char race);
void encounter_clear(void);
void restore_loaded_view(void);
int  push_text_context(int x1, int y1, int x2, int y2);
void pop_text_context(int ctx);
void text_context_select(int ctx);
void set_text_context(int ctx, int font, int color, int bg);
void text_context_set_indent(int ctx, int x, int y);
void text_context_get_origin(int ctx, int *x, int *y);
short text_wrap_height(unsigned char *s, int x, int y, int w);
void __cdecl text_printf(int id, ...);
void set_text_pos(int x, int y);
void set_text_colors(int color, int bg);
void draw_text(unsigned char *s);
unsigned char *text_get(int id);
char voice_enabled(void);
short dialog_voice_id(unsigned short node, unsigned short n);
unsigned voice_record_field(short v);
int  voice_play(short v);
int  voice_play_blocking(short v, int flags);
char voice_stream_refill(int h);
void voice_stop(int h);
int __cdecl AIL_sample_status(int h);
int  poll_event(void);
int  poll_input_event(void);
void mouse_wait_release(void);
void mouse_get_state(short *x, short *y);
void ui_get_event(int mask, struct ui_event *ev);
void save_screenshot_pcx(void);
void set_timer(int ms);
int  timer_expired(void);
int  get_ticks(void);
char *build_asset_path(int kind, int n);
int  q_movie_open(char *path, int flags);
void q_movie_close(void);
void q_movie_render_frame(void);
void q_frame_commit(void);
void q_movie_sync_frame(int a, int b);
void q_movie_wait_ticks(int n);
int  sub_06171c(void);                  /* random number */

void race_dialog_start(signed char race, unsigned short node);
void dialog_redraw(void);
void dialog_draw_portrait(short portrait);
void dialog_screen_to_text_pos(int ctx, struct point *p);
void dialog_text_to_screen_pos(int ctx, struct point *p);
unsigned short dialog_list_hit_test(struct point p);
short dialog_race_slot(signed char race);
short dialog_portrait_index(signed char race, short key);
short dialog_clip_find(signed char race, short from, short to, short kind, char random);
char dialog_is_interactive(void);
int dialog_clip_play(int clip);
void dialog_clip_open(int clip);
char dialog_clip_frame(void);
void dialog_clip_close(void);

#endif
