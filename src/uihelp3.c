/* SC3.EXE 0x16BE0-0x16EDF: ui_draw_help_frame. */
#include "sprite.h"

#pragma pack(1)
struct help_page {                      /* 0x16 bytes */
    unsigned short flags;               /* +0x00: kind (low 4 bits), 0x100 title, 0x200 no box,
                                           0x400 centred text, 0x800 no pause, 0xF000 arrow */
    int value;                          /* +0x02: picture, width or pause */
    short x, y;                         /* +0x06: 0 x = centred */
    char *title;                        /* +0x0A */
    char *text;                         /* +0x0E */
    short ax, ay;                       /* +0x12: the end of the arrow */
};
#pragma pack()

extern int cursor_h, cursor_half_h;
extern char dat_0a5cfc[];
extern unsigned char dat_0af064[];      /* the prompt for a key */
extern struct help_page dat_0af0b8[], dat_0af0e4[], dat_0af110[], dat_0af13c[], dat_0af5f8[],
    dat_0af910[], dat_0afcf0[], dat_0aff84[];

void draw_begin(void);
void draw_end(void);
int clear_screen(short color);
int read_picture_header(int id);
void clear_palette(void);
struct sprite *get_cached_picture(unsigned id, unsigned count);
void commit_palette(void);
void *load_font(int n);
void set_text_colors(int fg, int bg);
int text_wrap_height(char *s, int x, int y, int w);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
int push_text_context(int x, int y, int w, int h);
int text_context_select(int n);
int text_width(unsigned char *s);
void text_context_set_indent(int n, int x, int y);
void __cdecl text_printf(char *fmt, ...);
void pop_text_context(int n);
int draw_line(short x1, short y1, short x2, short y2);
int line_to(short x, short y);
void mark_dirty_rows(short y1, short y2);
void key_flush(void);
void mouse_wait_release(void);
void set_timer(int t);
int poll_event(void);
int timer_expired(void);
void draw_text_shadowed(int color, int x, int y, unsigned char *s);
int poll_key(void);
void clock_pause(void);
void clock_resume(void);
short get_draw_depth(void);
void set_draw_origin(short x, short y);
unsigned strlen(char *s);
#pragma intrinsic(strlen)

void ui_draw_help_frame(struct help_page *p)
{
    int r;
    int ctx;
    int x;
    int b;
    int h;
    int y;

    draw_begin();
    load_font(1);
    set_text_colors(0xE, -1);
    if (p->text)
        h = text_wrap_height(p->text, 1, 1, p->value);
    else
        h = 0;
    h += cursor_h;
    if ((p->flags & 0x100) && p->title)
        h += cursor_h * 2;
    if (p->x)
        x = p->x;
    else
        x = (0x280 - p->value) / 2;
    r = p->value + x;
    y = p->y;
    b = y + h;
    if (!(p->flags & 0x200)) {
        set_color(0);
        fill_rect(2, x, y, r, b);
        set_color(0xE);
        fill_rect(1, x, y, r, b);
    }
    ctx = push_text_context(x, y, r, b + cursor_h * 2);
    text_context_select(ctx);
    if ((p->flags & 0x100) && p->title) {
        text_context_set_indent(ctx, (p->value - text_width(p->title)) / 2, cursor_half_h);
        text_printf(dat_0a5cfc, p->title);
    }
    if (p->text) {
        if (p->flags & 0x400)
            text_context_set_indent(ctx, (p->value - text_width(p->text)) / 2,
                                    cursor_half_h + (p->title ? cursor_h * 2 : 0));
        text_printf(p->text);
    }
    pop_text_context(ctx);
    if (p->flags & 0xF000) {
        int t;
        int ay;
        int ax;
        short my;
        short mx;

        ax = p->ax;
        ay = p->ay;
        set_color(0xE);
        switch (p->flags & 0xF000) {
        case 0x1000:
        case 0x2000:
            if ((p->flags & 0xF000) != 0x1000)
                x = r;
            t = (b + y) / 2;
            mx = (ax + x) / 2;
            draw_line(x, t, mx, t);
            line_to(mx, ay);
            break;
        case 0x4000:
        case 0x8000:
            mx = (r + x) / 2;
            if ((p->flags & 0xF000) != 0x4000)
                y = b;
            t = y;
            my = (ay + y) / 2;
            draw_line(mx, t, mx, my);
            line_to(ax, my);
            break;
        }
        line_to(ax, ay);
        mark_dirty_rows(t, ay);
    }
    draw_end();
}
