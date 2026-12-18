/* The GUI engine, drafts.
   gui_group_draw (0x23F60): drawing a group - the screen under the topmost group put back, the
   bevelled frame, the title centred, the frames around its buttons (by the size of their picture,
   0x22 without one) and its scroll bars. Instructions match but for the addressing of the frame
   size (the original `[frames + frame*17 + 4]` against our pointer add) and the stack slots: the
   original puts x1 at [esp] and the argument at [esp+4], wcc386 always gives the argument the first
   slot (declaration orders move only the locals; search.py over 2000 orders). The second
   text_width() result is unused in the original; the dead store `x2 = x + text_width(t)` is what
   keeps `x - 4` and `+ 2` apart as there. It draws the saved screen of the slot above the topmost
   group (gui_groups[gui_group_depth], not [g]).
   gui_group_push (0x23920): opening a group of widgets - its descriptor copied onto the group
   stack and moved by a point, kept on the 640x480 screen (a group that leaves on the right or at
   the bottom is flipped to the other side of the point, else pushed back), the first widget of
   each kind remembered, the screen under it saved. Logic and the whole tail match; 123 bytes
   differ: the scheduling of the four `+= p.x/p.y` at the start (the original loads p.x, x1, y1,
   x2 first and p.y late) and with it the registers of both flips.
   The checked pointer to a widget of kind 2, the value and the maximum of a slider, the checked
   pointer to a slider, the value of a bar (0x24570-0x24B3F): the C is right (the instructions up to
   the first jump out match), but none of them can match in a file of its own: their success paths are not
   in the function - widget2_ptr_checked and slider_ptr jump into the unchecked tails at 0x25C56
   (widget2_ptr, `pop edx` of the push made here) and 0x26370 (widget3_ptr); the setters jump into
   the shared tails after widget3_ptr (0x26379-0x263CE) and after widget4_remove_last
   (sub_026f60, 0x26F60-0x26FCB) - the GUI engine is one module, 0x234B0-0x27FE0. The group
   variants fall through into the plain ones (as in wset3.c).
   Rewrite round 2, 24.11: gui_group_draw 52 -> 35 (--exact) with `sf = &bar->sprite->
   frames[bar->frame]; w = sf->w; h = sf->h;` (all instructions but the frame address now line
   up; left: the original `imul edi, frame, 17` + `[frames + edi + 4]` against our add, and the
   slots of g/x1/x2/y2 - g at [esp+4] between x1 [esp] and x2 [esp+8]). Tried: a local copy of
   the argument (worse), `frames[frame].w` directly, a frame-index local, a widget1 pointer,
   separate locals for the frame of each button (all worse). gui_group_push 54 -> 54: tried the
   four `+=` in the orders x1 y1 x2 y2 / x1 y1 y2 x2 / y1 x1 x2 y2, `x1 = x2 - w` in the x flip,
   `x1 * 2 - x2 >= 0`, px/py locals (int, short), `a = a + p.x` (worse: `+=` and `=` compile
   differently here); permute.py 8 rounds: nothing. */
#include "../sprite.h"

#pragma pack(1)
struct point {
    short x, y;
};
struct widget1 {                        /* 0x1E bytes */
    int x, y;                           /* +0x00 */
    int frames;                         /* +0x08 */
    int frame;                          /* +0x0C */
    unsigned short flags;               /* +0x10 */
    short pad12;
    short pad14;
    unsigned pic;                       /* +0x16: -1 none */
    struct sprite *sprite;              /* +0x1A */
};
struct widget2 {                        /* 0x1E bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    unsigned short flags;               /* +0x10 */
    char *tip;                          /* +0x12 */
    unsigned pic;                       /* +0x16 */
    void *sprite;                       /* +0x1A */
};
struct widget3 {                        /* 0x26 bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    int step;                           /* +0x10: the visible part of the range */
    int min;                            /* +0x14 */
    int value;                          /* +0x18 */
    int max;                            /* +0x1C */
    unsigned short flags;               /* +0x20 */
    char *label;                        /* +0x22 */
};
struct widget4 {                        /* 0x2A bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    int min;                            /* +0x10 */
    int value;                          /* +0x14 */
    int max;                            /* +0x18 */
    unsigned short flags;               /* +0x1C */
    int color_full;                     /* +0x1E */
    int color_empty;                    /* +0x22 */
    int f26;                            /* +0x26 */
};
struct gui_group {                      /* 0x4C bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    int base[6];                        /* +0x10: the first widget of each kind */
    unsigned short flags;               /* +0x28 */
    char *title;                        /* +0x2A */
    struct sprite save;                 /* +0x2E: the screen under the group */
};
#pragma pack()

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern struct widget1 ui_menu2_bar[16];
extern struct widget2 dat_0e47b0[100];
extern struct widget3 dat_0e5400[20];
extern struct widget4 dat_0e3748[100];
extern int ui_menu2_count;              /* widgets of kind 1 */
extern int dat_0b3348, dat_0b334c, dat_0b3350, dat_0b3354, dat_0b3358;
extern int gui_group_depth;                  /* the number of open groups */
extern struct gui_group gui_groups[];
extern char gui_draw_enabled;                 /* drawing of new widgets allowed */

struct sprite sprite_init(void);
void set_draw_origin(short x, short y);
int capture_rect(struct sprite *s, int x1, int y1, int x2, int y2);
void clock_pause(void);
char gui_group_test_flag(int g, unsigned short f);
void draw_begin(void);
void draw_end(void);
void draw_sprite_at(struct sprite *s, int x, int y);
void present_screen_cursor(void);
void sub_015170(int x1, int x2, int y1, int y2, int level, int step);
void sub_015210(int x1, int x2, int y1, int y2, int level, int step);
void *load_font(int n);
int text_width(char *s);
void set_text_pos(int x, int y);
void set_text_colors(int fg, int bg);
void draw_text(char *s);
char widget1_test_flags(int n, unsigned short f);
char widget3_test_flags(int n, unsigned short f);
int set_color(short c);
int move_to(short x, short y);
int line_to(short x, short y);
void widget3_draw_one(int n);
void widget4_draw_one(int n);
void slider_set_value(int n, int v);
void slider_set_max(int n, int v);

int gui_group_push(struct gui_group *d, struct point p)
{
    char draw;
    int g;
    int w;

    draw = gui_draw_enabled;
    gui_draw_enabled = 0;
    g = gui_group_depth;
    gui_groups[g] = *d;
    gui_groups[g].x1 += p.x;
    gui_groups[g].x2 += p.x;
    gui_groups[g].y1 += p.y;
    gui_groups[g].y2 += p.y;
    if (gui_groups[g].x2 > 639) {
        if (gui_groups[g].x1 - (gui_groups[g].x2 - gui_groups[g].x1) >= 0) {
            w = gui_groups[g].x2 - gui_groups[g].x1;
            gui_groups[g].x2 = gui_groups[g].x1;
            gui_groups[g].x1 -= w;
        } else {
            w = gui_groups[g].x2 - 639;
            gui_groups[g].x2 = 639;
            gui_groups[g].x1 -= w;
        }
    }
    if (gui_groups[gui_group_depth].x1 < 0) {
        gui_groups[gui_group_depth].x2 -= gui_groups[gui_group_depth].x1;
        gui_groups[gui_group_depth].x1 = 0;
    }
    if (gui_groups[gui_group_depth].y2 > 479) {
        if (gui_groups[gui_group_depth].y1 * 2 - gui_groups[gui_group_depth].y2 >= 0) {
            w = gui_groups[gui_group_depth].y2 - gui_groups[gui_group_depth].y1;
            gui_groups[gui_group_depth].y2 = gui_groups[gui_group_depth].y1;
            gui_groups[gui_group_depth].y1 -= w;
        } else {
            w = gui_groups[gui_group_depth].y2 - 479;
            gui_groups[gui_group_depth].y2 = 479;
            gui_groups[gui_group_depth].y1 -= w;
        }
    }
    if (gui_groups[gui_group_depth].y1 < 0) {
        gui_groups[gui_group_depth].y2 -= gui_groups[gui_group_depth].y1;
        gui_groups[gui_group_depth].y1 = 0;
    }
    gui_groups[gui_group_depth].base[0] = ui_menu2_count;
    gui_groups[gui_group_depth].base[1] = dat_0b3348;
    gui_groups[gui_group_depth].base[2] = dat_0b334c;
    gui_groups[gui_group_depth].base[3] = dat_0b3350;
    gui_groups[gui_group_depth].base[4] = dat_0b3354;
    gui_groups[gui_group_depth].base[5] = dat_0b3358;
    gui_groups[gui_group_depth].save = sprite_init();
    set_draw_origin(0, 0);
    capture_rect(&gui_groups[gui_group_depth].save, gui_groups[gui_group_depth].x1,
                 gui_groups[gui_group_depth].y1, gui_groups[gui_group_depth].x2,
                 gui_groups[gui_group_depth].y2);
    gui_group_depth++;
    clock_pause();
    gui_draw_enabled = draw;
    return g;
}

void gui_group_draw(int g)
{
    int x1;
    int x2;
    int y2;
    char *t;
    int w;
    int x;
    int y1;
    int h;
    int i;
    struct surface *sf;

    if (!gui_draw_enabled)
        return;
    x1 = gui_groups[g].x1;
    x2 = gui_groups[g].x2;
    y2 = gui_groups[g].y2;
    y1 = gui_groups[g].y1;
    if (gui_group_test_flag(g, 1))
        return;
    draw_begin();
    draw_sprite_at(&gui_groups[gui_group_depth].save, x1, y1);
    present_screen_cursor();
    sub_015170(x1, x2, y1, y2, 3, 7);
    sub_015210(x1, x2, y1, y2, 10, 1);
    t = gui_groups[g].title;
    if (t != 0 && *t != 0) {
        load_font(1);
        x = (x1 + x2 - text_width(t)) / 2;
        x -= 4;
        x2 = x + text_width(t);
        set_text_pos(x + 2, 12 + y1);
        set_text_colors(15, -1);
        draw_text(t);
    }
    for (i = gui_groups[g].base[0]; i < ui_menu2_count; i++) {
        if (!widget1_test_flags(i, 1)) {
            if (ui_menu2_bar[i].pic != -1) {
                sf = &ui_menu2_bar[i].sprite->frames[ui_menu2_bar[i].frame];
                w = sf->w;
                h = sf->h;
            } else {
                h = w = 0x22;
            }
            x1 = ui_menu2_bar[i].x - 1;
            y1 = ui_menu2_bar[i].y - 1;
            x2 = x1 + w + 1;
            y2 = y1 + h + 1;
            set_color(8);
            move_to(x1, y2);
            line_to(x1, y1);
            line_to(x2, y1);
            set_color(15);
            move_to(x2, y1);
            line_to(x2, y2);
            line_to(x1, y2);
        }
    }
    for (i = gui_groups[g].base[2]; i < dat_0b334c; i++) {
        if (!widget3_test_flags(i, 1)) {
            x1 = dat_0e5400[i].x1 - 1;
            x2 = dat_0e5400[i].x2 + 1;
            y1 = dat_0e5400[i].y1 - 1;
            y2 = dat_0e5400[i].y2 + 1;
            sub_015210(x1, x2, y1, y2, 1, 10);
        }
    }
    draw_end();
}

struct widget2 *widget2_ptr_checked(int n)
{
    if (n < 0 || n >= dat_0b3348)
        return 0;
    return &dat_0e47b0[n];
}

void slider_set_value_group(int g, int n, int v)
{
    slider_set_value((gui_group_depth ? gui_groups[g].base[2] : 0) + n, v);
}

void slider_set_value(int n, int v)
{
    if (n >= 0 && n < dat_0b334c && v != dat_0e5400[n].value) {
        dat_0e5400[n].value = v;
        dat_0e5400[n].min = MIN(dat_0e5400[n].min, dat_0e5400[n].value);
        dat_0e5400[n].max = MAX(dat_0e5400[n].max, dat_0e5400[n].value);
        widget3_draw_one(n);
    }
}

void slider_set_max_group(int g, int n, int v)
{
    slider_set_max((gui_group_depth ? gui_groups[g].base[2] : 0) + n, v);
}

void slider_set_max(int n, int v)
{
    if (n >= 0 && n < dat_0b334c && v != dat_0e5400[n].max) {
        dat_0e5400[n].max = v;
        dat_0e5400[n].min = MIN(dat_0e5400[n].min, dat_0e5400[n].max);
        dat_0e5400[n].value = MAX(dat_0e5400[n].min,
                                  MIN(dat_0e5400[n].max - dat_0e5400[n].step, dat_0e5400[n].value));
        widget3_draw_one(n);
    }
}

struct widget3 *slider_ptr(int n)
{
    if (n < 0 || n >= dat_0b334c)
        return 0;
    return &dat_0e5400[n];
}

void bar_set_value(int n, int v)
{
    if (n >= 0 && n < dat_0b3350 && v != dat_0e3748[n].value) {
        dat_0e3748[n].value = v;
        dat_0e3748[n].min = MIN(dat_0e3748[n].min, dat_0e3748[n].value);
        dat_0e3748[n].max = MAX(dat_0e3748[n].max, dat_0e3748[n].value);
        widget4_draw_one(n);
    }
}
