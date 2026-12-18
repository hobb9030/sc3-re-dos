/* GUI widgets, drafts: widget1_draw_one (0x25760, 560 bytes) and widget3_draw_one (0x26A30, 736).
   widget1_draw_one: a button - the one-pixel strips below and to the right of it saved
   (capture_rect) and put back after drawing, so a pressed button (flag 4, drawn one pixel lower
   and to the right) leaves no trace; its picture with the frame chosen by flag 2, or a 0x22 square
   with a white/grey edge. Differs by one instruction: the ternary leaves its value in EAX and moves
   it to EBX (`mov ebx, eax`), the original loads both arms straight into EBX; an if/else loads
   them into EBX but then the result of widget1_test_flags lands in BL instead of CL and the
   short copies of x and y swap registers. The stack slots of the locals differ too.
   widget3_draw_one: a slider - its track (flag 0x10: grey, the thumb raised when the range is
   wider than the visible part), or (flags 0x20/0x40) a black field, with flag 0x40 the filled
   part up to the thumb (red, or green with flag 0x80), the thumb. Differs by the stack slots of
   y1/y2 (in the original y1 [esp+0x10], x2 [0x14], y2 [0x18], x1 in EDI; no declaration or
   assignment order tried gives that while x1 stays in EDI) and the registers that follow.
   Tried (rewrite round, 24.11): widget1 - int w/h, a named y0 + h local (worse), five
   declaration orders, greedy declaration order (w after x, h after y0: 26 -> 25 lines);
   widget3 - all 24 declaration orders and all 24 load orders of x1/y1/x2/y2 (best: y2,
   x2, y1, x1 loads - 28 lines, slots still swapped). */
#include "sprite.h"

#pragma pack(1)
struct widget1 {                        /* 0x1E bytes */
    int x, y;                           /* +0x00 */
    int frames;                         /* +0x08 */
    int frame;                          /* +0x0C */
    unsigned short flags;               /* +0x10: 2 drawn, 4 pressed */
    short pad12;
    short pad14;
    unsigned pic;                       /* +0x16: -1 none */
    struct sprite *sprite;              /* +0x1A */
};
struct irect {
    int x1, y1, x2, y2;
};
struct widget3 {                        /* 0x26 bytes */
    struct irect r;                     /* +0x00 */
    int step;                           /* +0x10 */
    int min;                            /* +0x14 */
    int value;                          /* +0x18 */
    int max;                            /* +0x1C */
    unsigned short flags;               /* +0x20: 0x10 track, 0x20/0x40 field, 0x80 green */
    char *label;                        /* +0x22 */
};
#pragma pack()

extern struct widget1 ui_menu2_bar[16];
extern struct widget3 dat_0e5400[20];
extern char gui_draw_enabled;                 /* drawing enabled */

char widget1_test_flags(int n, unsigned short f);
char widget3_test_flags(int n, unsigned short f);
void widget3_thumb_rect(int n, struct irect *out);
void draw_begin(void);
void draw_end(void);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
void draw_sprite_at(struct sprite *s, int x, int y);
void set_draw_origin(short x, short y);
int move_to(short x, short y);
int line_to(short x, short y);

void widget1_draw_one(int n)
{
    struct sprite below, right;
    int x;
    long w;
    int y, x0, y0;
    long h;
    int fw, fh;
    struct surface *f;
    signed char cur;

    y0 = ui_menu2_bar[n].y;
    w = h = 0x22;
    x = ui_menu2_bar[n].x;
    y = y0;
    x0 = x;
    if (gui_draw_enabled && !widget1_test_flags(n, 1)) {
        if (ui_menu2_bar[n].pic != -1) {
            f = &ui_menu2_bar[n].sprite->frames[ui_menu2_bar[n].frame];
            w = f->w;
            h = f->h;
        }
        below = sprite_init();
        right = sprite_init();
        set_draw_origin(0, 0);
        capture_rect(&below, x0, y0 + h, x0 + w, h + y0);
        capture_rect(&right, x0 + w, y0, x0 + w, y0 + h);
        cur = widget1_test_flags(n, 2) ? ui_menu2_bar[n].frames : ui_menu2_bar[n].frame;
        if (widget1_test_flags(n, 4)) {
            x += 1;
            y++;
        }
        draw_begin();
        if (ui_menu2_bar[n].pic != -1) {
            ui_menu2_bar[n].sprite->cur = cur;
            draw_sprite_at(ui_menu2_bar[n].sprite, x, y);
        } else {
            fw = 0x22;
            fh = 0x22;
            set_color(0xF);
            fill_rect(1, x, y, fw + x, y + fh);
            set_color(8);
            move_to(x, y);
            line_to(x + fw, y);
            move_to(x, y);
            line_to(x, y + fh);
        }
        draw_sprite_at(&below, x0, y0 + h);
        draw_sprite_at(&right, x0 + w, y0);
        draw_end();
        sprite_free(&below);
        sprite_free(&right);
    }
}

void widget3_draw_one(int n)
{
    struct irect t;
    int x2;
    int y1;
    int x1;
    int y2;

    if (gui_draw_enabled && !widget3_test_flags(n, 1)) {
        y2 = dat_0e5400[n].r.y2;
        x2 = dat_0e5400[n].r.x2;
        y1 = dat_0e5400[n].r.y1;
        x1 = dat_0e5400[n].r.x1;
        widget3_thumb_rect(n, &t);
        draw_begin();
        if (widget3_test_flags(n, 0x10)) {
            set_color(8);
            fill_rect(2, x1, y1, x2, y2);
            if (dat_0e5400[n].max - dat_0e5400[n].min > dat_0e5400[n].step) {
                set_color(7);
                fill_rect(2, t.x1, t.y1, t.x2, t.y2);
                set_color(0x37);
                move_to(t.x2, t.y1);
                line_to(t.x2, t.y2);
                line_to(t.x1, t.y2);
                set_color(0x1F);
                move_to(t.x1, t.y2);
                line_to(t.x1, t.y1);
                line_to(t.x2, t.y1);
            }
        }
        if (widget3_test_flags(n, 0x20) || widget3_test_flags(n, 0x40)) {
            set_color(0);
            fill_rect(2, x1, y1, x2, y2);
            if (widget3_test_flags(n, 0x40) && dat_0e5400[n].max - dat_0e5400[n].min != 0) {
                set_color(widget3_test_flags(n, 0x80) ? 2 : 4);
                fill_rect(2, x1, y1, t.x1, y2);
                set_color(0x15);
                fill_rect(1, x1, y1, x2, y2);
                set_color(0x1A);
                move_to(x1, y2);
                line_to(x2, y2);
                line_to(x2, y1 - 1);
            }
            set_color(7);
            fill_rect(2, t.x1, t.y1, t.x2, t.y2);
            set_color(0x37);
            fill_rect(1, t.x1, t.y1, t.x2, t.y2);
            set_color(0x1F);
            move_to(t.x1, t.y2 - 1);
            line_to(t.x1, t.y1);
            line_to(t.x2, t.y1);
        }
        draw_end();
    }
}
