/* Menu widgets, SC3.EXE 0x303F0-0x3083F: ui_widget_run_button - pressing button n of the
   button table: a click sound, the button drawn pressed (its picture moved one pixel down and
   right, a dark edge at the top and left), then, while a mouse button is held, drawn pressed or
   released as the mouse enters or leaves it; finally the label (or the old picture) is drawn
   back. The result is true when the mouse (with use_mouse) is over the same button at the
   press and at the release.
   State (rewrite round, 24.11): 186 -> 24 lines, only stack slots and one register pair
   differ. What helped: draw_sprite_at declared with int x, y (the callers pass (int)x1 + 1,
   the CSE of the capture_rect argument, not a short), the event handling a switch on
   ev.type (case 2 / case 8), the button under the mouse in its own variable `hit` = -1 before
   the search loop, `tooltip_hover = tooltip_shown = -1` (shown is stored first), the label
   test as `if (label && *label) set_label else redraw`, declaration order found by a greedy
   over swaps (62 -> 26), permute.py: `loop = 1` before `cur = start` (24).
   Left: the slots of end, x2, cur and of the compiler temps x1 - 1, y1 - 1, y2 + 1 (a cycle
   among multi-block temps; declarations no longer move them), and x1 - 1 / y2 + 1 in
   esi/eax swapped at the first move_to. Behaviour: equiv.py 200 runs equivalent (30%
   coverage, the loop waits for events). */
#include "../sprite.h"

#pragma pack(1)
struct ui_widget {                  /* 0x1D bytes */
    int x, y, h, w;                 /* +0x00 */
    char f10;
    signed char color;              /* +0x11: fill */
    signed char hi, lo;             /* +0x12: frame colours */
    char f14;
    char *label;                    /* +0x15 */
    char *tooltip;                  /* +0x19 */
};
struct ev {
    unsigned type;                  /* 2 mouse move, 8 button released */
    int key;
    int f8;
    short x, y;                     /* +0x0C */
    int f10;
};
#pragma pack()

extern struct ui_widget ui_button_bar[];
extern int ui_button_count;
extern short tooltip_hover, tooltip_shown;

int mouse_get_state(short *px, short *py);
void play_sfx(short n, int loops, void *eos);
void draw_begin(void);
void draw_end(void);
void push_draw_origin(short x, short y);
void pop_draw_origin(void);
struct sprite sprite_init(void);
int capture_rect(struct sprite *s, int x1, int y1, int x2, int y2);
void sprite_free(struct sprite *s);
int set_color(short c);
int move_to(short x, short y);
int line_to(short x, short y);
void draw_sprite_at(struct sprite *s, int x, int y);
void delay_ticks(int n);
int mouse_buttons(void);
int ui_get_event(int mask, struct ev *e);
void ui_tooltip_erase(void);
void ui_widget_draw_frame(short i);
int ui_widget_set_label(short i, char *s, short color);

char ui_widget_run_button(short n, char *label, char use_mouse)
{
    struct sprite save;
    short mx;
    short my;
    short i;
    short start;
    struct ev ev;
    short x1;
    short cur;
    short loop;
    short end;
    short y2;
    short x2;
    short hit;
    short y1;

    end = -1;
    start = -1;
    if (use_mouse) {
        mouse_get_state(&mx, &my);
        for (i = 0; i < ui_button_count; i++) {
            if (mx >= ui_button_bar[i].x && mx <= ui_button_bar[i].x + ui_button_bar[i].w &&
                my >= ui_button_bar[i].y && my <= ui_button_bar[i].y + ui_button_bar[i].h) {
                start = i;
                break;
            }
        }
    }
    play_sfx(0xF10, 1, 0);
    draw_begin();
    push_draw_origin(0, 0);
    save = sprite_init();
    capture_rect(&save, x1 = (short)ui_button_bar[n].x + 2, y1 = (short)ui_button_bar[n].y + 2,
                 x2 = (short)ui_button_bar[n].x + (short)ui_button_bar[n].w - 3,
                 y2 = (short)ui_button_bar[n].y + (short)ui_button_bar[n].h - 3);
    set_color(ui_button_bar[n].color);
    move_to(x1 - 1, y2 + 1);
    line_to(x1 - 1, y1 - 1);
    line_to(x2 + 1, y1 - 1);
    draw_sprite_at(&save, x1 + 1, y1 + 1);
    draw_end();
    delay_ticks(150);
    if (mouse_buttons()) {
        loop = 1;
        cur = start;
        do {
            ui_get_event(0x7FFF, &ev);
            switch (ev.type) {
            case 2:
                mx = ev.x;
                my = ev.y;
                hit = -1;
                for (i = 0; i < ui_button_count; i++) {
                    if (mx >= ui_button_bar[i].x && mx <= ui_button_bar[i].x + ui_button_bar[i].w &&
                        my >= ui_button_bar[i].y && my <= ui_button_bar[i].y + ui_button_bar[i].h) {
                        hit = i;
                        break;
                    }
                }
                if (hit == -1)
                    tooltip_hover = tooltip_shown = -1;
                if (hit != cur) {
                    ui_tooltip_erase();
                    draw_begin();
                    if (hit == n) {
                        set_color(ui_button_bar[n].color);
                        move_to(x1 - 1, y2 + 1);
                        line_to(x1 - 1, y1 - 1);
                        line_to(x2 + 1, y1 - 1);
                        draw_sprite_at(&save, x1 + 1, y1 + 1);
                    } else {
                        draw_sprite_at(&save, x1, y1);
                        ui_widget_draw_frame(n);
                        set_color(0xF);
                        move_to(x1 - 1, y2 + 1);
                        line_to(x1 - 1, y1 - 1);
                        line_to(x2 + 1, y1 - 1);
                    }
                    draw_end();
                    cur = hit;
                }
                break;
            case 8:
                loop = 0;
                break;
            }
        } while (loop);
    }
    if (use_mouse) {
        mouse_get_state(&mx, &my);
        for (i = 0; i < ui_button_count; i++) {
            if (mx >= ui_button_bar[i].x && mx <= ui_button_bar[i].x + ui_button_bar[i].w &&
                my >= ui_button_bar[i].y && my <= ui_button_bar[i].y + ui_button_bar[i].h) {
                end = i;
                break;
            }
        }
    }
    draw_begin();
    if (label && *label)
        ui_widget_set_label(n, label, 0xC);
    else {
        draw_sprite_at(&save, x1, y1);
        ui_widget_draw_frame(n);
    }
    if (save.used)
        sprite_free(&save);
    pop_draw_origin();
    set_color(0xF);
    move_to(x1 - 1, y2 + 1);
    line_to(x1 - 1, y1 - 1);
    line_to(x2 + 1, y1 - 1);
    draw_end();
    return start == end;
}
