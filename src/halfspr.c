/* A sprite at half size and palette fades, SC3.EXE 0x13DF0-0x13FAF (the rest of the module,
   sub_013fb0 and the credits, in wip/halfswip.c): the next frame of a sprite
   drawn at half size (every other pixel and row), fading a range of colours in from black,
   blacking a range out. */
#include "sprite.h"

extern short screen_pitch;

struct surface *next_sprite_frame(struct sprite *s);
struct surface *decompress_surface(struct surface *s, short in_place);
unsigned char *get_pixel_addr(short x, short y);
void mark_dirty_rows(short y1, short y2);
void set_palette_range(unsigned char *pal, int first, int last);
void delay_ticks(int n);
int poll_input_event(void);
void mouse_wait_release(void);
void hide_mouse_cursor(void);
void set_palette_filter_hook(unsigned char *(*fn)(unsigned char *, int, int));
void reset_palette_lut(void);
int clear_screen(short color);
void present_screen_cursor(void);
void sfx_stop(short n);
int sfx_is_playing(short n);
void play_sfx(short n, int loops, void *eos);
void music_set_sequence_volume(short n, unsigned char v, int ms);
void music_play_with_trigger(short n, void *fn);
void melee_play_menu_music(void);
void *load_font(int n);
int poll_event(void);
void fade_out_palette(unsigned char *pal, short step);
int text_width(unsigned char *s);
void set_text_colors(int fg, int bg);
void set_text_pos(int x, int y);
void draw_text(unsigned char *s);
int read_picture_header(int id);
int load_sprite(struct sprite *s, unsigned id);
void commit_palette(void);
void set_cursor_arrow(void);
char *strchr(char *s, int c);
#pragma intrinsic(strchr)

#pragma pack(1)
struct credit {                         /* 6 bytes */
    unsigned short kind;                /* 0-3 a picture in a corner, 4 a title, 5 a line */
    char *text;                         /* or the picture */
};
#pragma pack()

extern struct credit dat_0ae82c[0x110];
extern struct {
    int x, y;
} dat_0ae80c[4];
extern int cursor_h;
extern unsigned char palette_lut[768];

int sub_013df0(struct sprite *s, short x, short y)
{
    struct surface *f;
    short y1;
    unsigned char *dst;
    short x1;
    short i;
    short w;
    short x2;
    short h;
    short y2;
    unsigned char *src;

    if (!s || s->magic != SPRITE_MAGIC)
        return -999;
    if (!s->used)
        return -999;
    f = next_sprite_frame(s);
    if (!f->w || !f->h)
        return -999;
    if (f->packed) {
        f = decompress_surface(f, 0);
        if (!f)
            return -999;
    }
    src = *f->pixels;
    dst = get_pixel_addr(x, y);
    x1 = f->x + draw_x;
    y1 = f->y + draw_y;
    x2 = x1 + f->w - 1;
    y2 = y1 + f->h - 1;
    w = (x2 - x1 + 1) / 2;
    h = (y2 - y1 + 1) / 2;
    while (h-- > 0) {
        for (i = 0; i < w; i++) {
            *dst++ = *src;
            src += 2;
        }
        dst += screen_pitch - w;
        src += (x2 - x1 + 2) & ~1;
    }
    mark_dirty_rows(y + y1, y + y2);
    return 0;
}

/* fade colour N in from black to grey 0x3F */
void sub_013f60(char slow, int n)
{
    unsigned char rgb[3];
    int i;

    for (i = 0; i < 0x40; i += 2) {
        rgb[0] = i;
        rgb[1] = i;
        rgb[2] = i;
        delay_ticks(slow ? 0x1E : 0x14);
        set_palette_range(rgb, n, n);
    }
}
