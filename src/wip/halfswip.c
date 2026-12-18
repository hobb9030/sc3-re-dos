/* A sprite at half size, palette fades and the credits, drafts: sub_013fb0 (0x13FB0, matches,
   but the jump table of sub_013ff0 follows it at 0x13FD4), sub_013ff0 (0x13FF0).
   From SC3.EXE 0x13DF0-0x14527: the next frame of a sprite
   drawn at half size (every other pixel and row), fading a range of colours in from black,
   blacking a range out.
   Rewrite round, 24.11: sub_013ff0 stays at 36 lines: only three stack slots differ, a cycle
   y -> [esp+2Ch] (orig 20h), i*6 (the strength-reduced index) -> 28h (orig 2Ch), i -> 20h (orig
   28h); all are multi-block ints, so declarations cannot move them (search.py --decls --split,
   3000 orders: no change; permute.py 8 rounds: nothing). Also tried: a short local for the
   kind in the sub_013df0 call (worse), `sp = &spr` (same). The code itself is identical. */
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

int sub_013df0(struct sprite *s, short x, short y);
void sub_013f60(char slow, int n);

void sub_013fb0(int n)
{
    unsigned char rgb[3];

    rgb[0] = 0;
    rgb[1] = 0;
    rgb[2] = 0;
    set_palette_range(rgb, n, n);
}

/* the credits: pictures in the corners and lines faded in one by one; a click or a key stops them */
void sub_013ff0(char slow)
{
    struct sprite spr;
    unsigned i, j;
    int y, x, lines, maxw, w, x2, w2;
    short sfx;
    char *p;

    poll_input_event();
    mouse_wait_release();
    hide_mouse_cursor();
    set_palette_filter_hook(0);
    reset_palette_lut();
    clear_screen(0);
    present_screen_cursor();
    sfx_stop(-1);
    music_set_sequence_volume(-2, 0, 2000);
    delay_ticks(2000);
    music_play_with_trigger(6, 0);
    spr = sprite_init();
    sfx = 0;
    load_font(1);
    y = 0;
    for (i = 0; i < 0x110 && !poll_event(); i++) {
        switch (dat_0ae82c[i].kind) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (sfx)
                while (sfx_is_playing(sfx) && !poll_event())
                    ;
            sfx = 0;
            if (slow) {
                switch ((unsigned)dat_0ae82c[i].text) {
                case 0x3200011:
                    sfx = 0xF0C;
                    break;
                case 0x3200029:
                    sfx = 0xF0D;
                    break;
                case 0x320000C:
                    sfx = 0xF0E;
                    break;
                case 0x3200002:
                    sfx = 0xF0F;
                    break;
                }
            }
            lines = 0;
            maxw = 0;
            for (j = i + 1; j < 0x110; j++) {
                switch (dat_0ae82c[j].kind) {
                case 4:
                    lines += 2;
                    w = text_width(dat_0ae82c[j].text);
                    break;
                case 5:
                    lines++;
                    w = text_width(dat_0ae82c[j].text) + 0x10;
                    if (strchr(dat_0ae82c[j].text, ':')) {
                        w += 0x14;
                        if (w > 0x13F)
                            w = 0x13F;
                    }
                    break;
                default:
                    j = 0x110;
                    break;
                }
                if (w > maxw)
                    maxw = w;
            }
            if (y > 0) {
                present_screen_cursor();
                delay_ticks(2000);
                fade_out_palette(palette_lut, 1);
                clear_screen(0);
                present_screen_cursor();
            }
            if (poll_event())
                break;
            x = (0x27F - maxw) / 2;
            y = (0x1DF - cursor_h * lines) / 2;
            read_picture_header(0x3200000);
            load_sprite(&spr, (unsigned)dat_0ae82c[i].text);
            sub_013df0(&spr, dat_0ae80c[(short)dat_0ae82c[i].kind].x, dat_0ae80c[(short)dat_0ae82c[i].kind].y);
            sprite_free(&spr);
            commit_palette();
            present_screen_cursor();
            if (sfx)
                play_sfx(sfx, 1, 0);
            break;
        case 4:
            y += cursor_h;
            sub_013fb0(0xFF);
            set_text_colors(0xFF, -1);
            set_text_pos(x, y);
            draw_text(dat_0ae82c[i].text);
            present_screen_cursor();
            sub_013f60(slow, 0xFF);
            set_text_colors(0xF, -1);
            set_text_pos(x, y);
            draw_text(dat_0ae82c[i].text);
            y += cursor_h;
            present_screen_cursor();
            break;
        case 5:
            sub_013fb0(0xFF);
            p = strchr(dat_0ae82c[i].text, ':');
            x2 = x + 0x10;
            if (p) {
                *p++ = 0;
                w2 = 0x27F - text_width(p) - 0x32;
                set_text_colors(0xFF, -1);
                set_text_pos(x2, y);
                draw_text(dat_0ae82c[i].text);
                set_text_pos(w2, y);
                draw_text(p);
                present_screen_cursor();
                sub_013f60(slow, 0xFF);
                set_text_colors(0xF, -1);
                set_text_pos(x2, y);
                draw_text(dat_0ae82c[i].text);
                set_text_pos(w2, y);
                draw_text(p--);
                present_screen_cursor();
                *p = ':';
            } else {
                set_text_colors(0xFF, -1);
                set_text_pos(x2, y);
                draw_text(dat_0ae82c[i].text);
                present_screen_cursor();
                sub_013f60(slow, 0xFF);
                set_text_colors(0xF, -1);
                set_text_pos(x2, y);
                draw_text(dat_0ae82c[i].text);
                present_screen_cursor();
            }
            y += cursor_h;
            break;
        }
    }
    sfx_stop(-2);
    music_set_sequence_volume(-2, 0, 4000);
    delay_ticks(1000);
    fade_out_palette(palette_lut, 1);
    clear_screen(0);
    present_screen_cursor();
    delay_ticks(3000);
    melee_play_menu_music();
    set_cursor_arrow();
    poll_input_event();
}
