/* Help screens, SC3.EXE 0x16EE0-0x1716A (ui_wait_key_or_timeout, ui_play_help_pages,
   show_help_screen): a help is a list of pages of 0x16 bytes - a picture, a framed text with an optional title and an arrow to a point of the screen, a pause, a prompt
   for a key - played over the saved screen (F1). */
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

void sub_016b90(int pic);
void ui_draw_help_frame(struct help_page *p);

/* wait for a key or a click, or T ticks (0 = no limit) */
void ui_wait_key_or_timeout(int t)
{
    key_flush();
    mouse_wait_release();
    if (t) {
        set_timer(t);
        while (!poll_event() && !timer_expired())
            ;
    } else {
        while (!poll_event())
            ;
    }
}

void ui_play_help_pages(struct help_page *pages, int n)
{
    int i;
    struct help_page *p;

    for (i = 0; i < n; i++) {
        p = &pages[i];
        switch (p->flags & 0xF) {
        case 1:
            sub_016b90(p->value);
            break;
        case 2:
            ui_draw_help_frame(p);
            if (p->text && !(p->flags & 0x800))
                ui_wait_key_or_timeout(strlen(p->text) * 20);
            break;
        case 4:
            ui_wait_key_or_timeout(p->value);
            break;
        case 8:
            ui_wait_key_or_timeout(250);
            draw_begin();
            load_font(1);
            draw_text_shadowed(0xE, (0x27F - text_width(dat_0af064)) / 2, 0x1C7, dat_0af064);
            draw_end();
            ui_wait_key_or_timeout(0);
            break;
        }
        mouse_wait_release();
        if (poll_key() == 0x1B)
            break;
    }
}

void show_help_screen(char which)
{
    struct sprite save;
    char depth;

    clock_pause();
    depth = get_draw_depth();
    if (depth)
        draw_end();
    set_draw_origin(0, 0);
    save = sprite_init();
    capture_rect(&save, 0, 0, 0x27F, 0x1DF);
    switch (which) {
    case 7:
        ui_play_help_pages(dat_0af0b8, 2);
        break;
    case 8:
        ui_play_help_pages(dat_0af0e4, 2);
        break;
    case 9:
        ui_play_help_pages(dat_0af110, 2);
        break;
    case 1:
        ui_play_help_pages(dat_0af13c, 0x37);
        break;
    case 2:
        ui_play_help_pages(dat_0af5f8, 0x24);
        break;
    case 3:
        ui_play_help_pages(dat_0af910, 0x2D);
        break;
    case 4:
        ui_play_help_pages(dat_0afcf0, 0x1E);
        break;
    case 6:
        ui_play_help_pages(dat_0aff84, 2);
        break;
    }
    mouse_wait_release();
    key_flush();
    draw_sprite(&save);
    sprite_free(&save);
    if (depth)
        draw_begin();
    if (which != (char)7 && which != (char)8 && which != (char)6)
        clock_resume();
}
