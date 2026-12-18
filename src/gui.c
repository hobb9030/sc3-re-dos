/* The GUI engine, SC3.EXE 0x234B0-0x2362F: gui_dispatch_event (an event offered to the widgets of
   every kind in turn - only to the kind of the widget being pressed, if one is - then to the
   groups; the first that takes it ends the search), gui_set_draw_enabled, gui_init,
   gui_draw_all. */
#include "sprite.h"

extern char gui_draw_enabled;                 /* drawing of new widgets allowed */
extern struct sprite dat_0e5710;        /* the screen under a tooltip */
extern int cursor_h;

void gui_groups_reset(void);
void gui_group_redraw(void);
void widget1_reset(void);
void widget2_reset(void);
void widget3_reset(void);
void widget4_reset(void);
void widget5_reset(void);
void widget6_reset(void);
void widget1_draw_all(void);
void widget2_draw_all(void);
void widget3_draw_all(void);
void widget4_draw_all(void);
void widget5_draw_all(void);
void draw_begin(void);
void draw_end(void);
void set_draw_origin(short x, short y);
void widget6_draw_all(void);
int get_ticks(void);
void *load_font(int n);
int text_width(unsigned char *s);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
void set_text_pos(int x, int y);
void set_text_colors(int fg, int bg);
void draw_text(unsigned char *s);

#pragma pack(1)
struct point {
    short x, y;
};
struct ev {
    unsigned type;
    int key;                            /* +0x04 */
    int f8;
    struct point p;                     /* +0x0C */
};
#pragma pack()

extern signed char gui_pressed_kind;          /* the kind of the widget being pressed, -1 none */

char widget1_handle_event(struct ev *e);
char widget2_handle_event(struct ev *e);
char widget3_handle_event(struct ev *e);
char widget4_handle_event(struct ev *e);
char widget5_handle_event(struct ev *e);
char widget6_handle_event(struct ev *e);
char gui_group_handle_event(struct ev *e);

extern int dat_0b3338, dat_0b333c;      /* the widget under the mouse, since when */
extern unsigned char dat_0b3334;        /* its kind */
extern char ui_menu2_bar[], dat_0e47b0[], dat_0e5400[], dat_0e3748[], dat_0e2820[], dat_0e56f8[];

char gui_dispatch_event(struct ev *e)
{
    int r;

    r = 0;
    if (gui_pressed_kind == (signed char)-1 || gui_pressed_kind == (signed char)1)
        r = widget1_handle_event(e);
    if (!r && (gui_pressed_kind == (signed char)-1 || gui_pressed_kind == (signed char)2))
        r = widget2_handle_event(e);
    if (!r && (gui_pressed_kind == (signed char)-1 || gui_pressed_kind == (signed char)3))
        r = widget3_handle_event(e);
    if (!r && (gui_pressed_kind == (signed char)-1 || gui_pressed_kind == (signed char)4))
        r = widget4_handle_event(e);
    if (!r && (gui_pressed_kind == (signed char)-1 || gui_pressed_kind == (signed char)5))
        r = widget5_handle_event(e);
    if (!r && (gui_pressed_kind == (signed char)-1 || gui_pressed_kind == (signed char)6))
        r = widget6_handle_event(e);
    if (!r && (gui_pressed_kind == (signed char)-1 || gui_pressed_kind == (signed char)0))
        r = gui_group_handle_event(e);
    return r;
}

void gui_set_draw_enabled(char on)
{
    gui_draw_enabled = on;
}

void gui_init(void)
{
    dat_0e5710 = sprite_init();
    gui_groups_reset();
    widget1_reset();
    widget2_reset();
    widget3_reset();
    widget4_reset();
    widget5_reset();
    widget6_reset();
}

void gui_draw_all(void)
{
    draw_begin();
    gui_group_redraw();
    widget1_draw_all();
    widget2_draw_all();
    widget3_draw_all();
    widget4_draw_all();
    widget5_draw_all();
    draw_end();
}
