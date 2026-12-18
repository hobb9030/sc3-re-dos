/* Drafts: draw_circle_tinted (0x154E0, the module of ui_post_event 0x15040-0x1603F: a circle on the
   screen, optionally with its inside tinted) and ui_volume_control (0x16400, the module of
   ui_draw_panel_title 0x16280-0x16B8F: the volume control panel, F4).
   draw_circle_tinted: same logic (equiv.py: 200 runs, 98% of the original executed); differs by the
   registers of the start/end of the first row and of the loop variables, the strength-reduced
   copies of cx+-x/cy+-y and their stack slots (1344 bytes against 1392).
   Rewrite round (24.11, wave 4): draw_circle_tinted 366 -> 93 lines (--exact), now 1392 bytes
   like the original: the first row reuses x as its counter (edi, as the main loop), has its own
   pointer `s` (a pointer shared with the row loops puts j/p of 3 row loops in swapped
   registers), x is in a register; then a declaration order (700 random orders, best kept).
   equiv.py 200 runs: equivalent, 98%. Left (24 lines by shape): in the rows cy+y / cy+x the
   original converts i to short through the stack temp and row directly (we: the other way),
   one put_pixel temp, and the slots of cx and of the strength-reduced cx+-x/cy+-y copies.
   Tried: y dropped (use r) - worse; row inlined as an expression per row (16 combos) - worse;
   `end` before `i`, `row < 0x1E0` per row (16 combos) - no change; permute.py 8 rounds -
   only `end = cx; end += x` (kept out).
   ui_volume_control: same code everywhere but registers - the clamped volume of the left/right
   keys and of the mouse is computed in eax, the original in edx (with an int variable the mouse
   path matches, then the keys do not), the row in the mouse-move case (1552 bytes against
   1568). Its jump table (0x163F0) follows ui_draw_slider (wip/upanwip.c).
   Rewrite round, 24.11: ui_volume_control 63 -> 36 lines (--exact): the left/right keys clamp an
   int `n` with if (`n = vol - 13; if (n < 0) n = 0;`), store it and pass the field
   (`set_music_volume(volume_items[sel].vol)`), then a declaration order (search.py, 1200
   orders). Left: y/the i*6 index swap ebp/edi in the drawing loop, the row of the mouse-move
   case is computed in eax (orig edx), and the key paths still compute n in eax and re-read
   the field (the original computes in edx, `mov dl,[edx+..]`, and passes `mov al, dl`).
   Tried: the clamps as ?: with int/unsigned char n (n then goes to dl but via `mov dl, al`),
   `(unsigned char)n` / `n` as the argument, the row as `cursor_half_h + pos.y - 0x78`,
   `pos.y - 0x78 + cursor_half_h` (worse), through `y`. */
#include "sprite.h"

#pragma pack(1)
struct point {
    short x, y;
};

struct ev {                         /* 0x14 bytes */
    int type;                       /* 1 key, 2 mouse moved, 4 button down */
    int key;                        /* +0x04: the key or the buttons */
    int f8;
    struct point pos;               /* +0x0C */
    int time;                       /* +0x10 */
};

struct audio_item {                 /* 6 bytes, a line of the volume panel */
    char *label;
    char on;                        /* +0x04 */
    unsigned char vol;              /* +0x05: 0..127 */
};
#pragma pack()

extern int cursor_h, cursor_half_h;
extern struct audio_item volume_items[6]; /* music, sounds, voices, text, and two buttons */
extern char dat_0a1110[];           /* "Volume Control" */
extern char dat_0a1120[];           /* "On" */
extern char dat_0a1124[];           /* "Off" */
extern char dat_0a1128[];           /* "" */
extern char dat_0a112c[];           /* "%s %s" */

unsigned char *get_pixel_addr(short x, short y);
int put_pixel(short x, short y, short c);

void draw_begin(void);
void draw_end(void);
void interface_enter_fullscreen(char full);
void interface_leave_fullscreen(void);
char sub_015ae0(struct point p, int x1, int y1, int x2, int y2);
int ui_get_event(int mask, struct ev *e);
void ui_draw_panel_title(char *s);
void ui_erase_panel_title(void);
void ui_draw_slider(int x1, int y1, int x2, int y2, char active, unsigned char value);
struct font *load_font(int n);
void draw_text_shadowed(int color, int x, int y, char *s);
int sprintf(char *buf, char *fmt, ...);
void play_sfx(short n, int loops, void *eos);
void save_screenshot_pcx(void);
char music_enable(char on);
char sound_enable(char on);
char voice_enable(char on);
char music_enabled(void);
char sound_enabled(void);
char voice_enabled(void);
void dialog_text_mode_set(char m);
char dialog_text_mode_get(void);
unsigned char music_volume(void);
unsigned char sound_volume(void);
unsigned char voice_volume(void);
unsigned char set_music_volume(unsigned char v);
unsigned char set_sound_volume(unsigned char v);
unsigned char set_voice_volume(unsigned char v);

/* A circle of radius r around (cx, cy) in colour `color` (midpoint algorithm); with mode 2 the
   pixels inside are first shifted by `add` (another shade of the palette), every row once. */
void draw_circle_tinted(int mode, int cx, int cy, int r, int add, short color)
{
    int row;
    int j;
    int d;
    unsigned char *p;
    char done[0x1E0];
    int i;
    int end;
    unsigned char *s;
    int y;
    int x;

    if (r > 0x280)
        r = 0x280;
    memset(done, 0, sizeof done);
    if (mode == 2) {
        end = cx + r;
        x = cx - r;
        if (x < 0)
            x = 0;
        if (end > 0x256)
            end = 0x255;
        s = get_pixel_addr(x, cy);
        for (; x <= end; x++)
            put_pixel(x, cy, *s++ + add);
        done[cy] = 1;
    }
    y = r;
    d = 3 - 2 * y;
    for (x = 1; x <= y; x++) {
        if (mode == 2) {
            row = cy - y;
            if (row >= 0 && !done[row]) {
                done[row] = 1;
                i = cx - x + 1;
                end = cx + x;
                if (i < 0)
                    i = 0;
                if (end > 0x255)
                    end = 0x255;
                p = get_pixel_addr(i, row);
                for (j = i; j < end; j++)
                    *p++ += add;
            }
            row = cy + y;
            if (row <= 0x1DF && !done[row]) {
                done[row] = 1;
                i = cx - x + 1;
                end = cx + x;
                if (i < 0)
                    i = 0;
                if (end > 0x255)
                    end = 0x255;
                p = get_pixel_addr(i, row);
                for (j = i; j < end; j++)
                    *p++ += add;
            }
            row = cy - x;
            if (row >= 0 && !done[row]) {
                done[row] = 1;
                i = cx - y + 1;
                end = cx + y;
                if (i < 0)
                    i = 0;
                if (end > 0x255)
                    end = 0x255;
                p = get_pixel_addr(i, row);
                for (j = i; j < end; j++)
                    *p++ += add;
            }
            row = cy + x;
            if (row <= 0x1DF && !done[row]) {
                done[row] = 1;
                i = cx - y + 1;
                end = cx + y;
                if (i < 0)
                    i = 0;
                if (end > 0x255)
                    end = 0x255;
                p = get_pixel_addr(i, row);
                for (j = i; j < end; j++)
                    *p++ += add;
            }
        }
        put_pixel(cx + x, cy + y, color);
        put_pixel(cx + x, cy - y, color);
        put_pixel(cx - x, cy + y, color);
        put_pixel(cx - x, cy - y, color);
        put_pixel(cx + y, cy + x, color);
        put_pixel(cx + y, cy - x, color);
        put_pixel(cx - y, cy + x, color);
        put_pixel(cx - y, cy - x, color);
        if (d < 0)
            d = d + 4 * x + 6;
        else {
            d = d + 4 * (x - y) + 10;
            y--;
        }
    }
}

/* The volume control panel: music, sounds and voices (on/off and a slider each), the dialog
   text, and two buttons: keep (Enter) and cancel (Esc, puts back the settings it started
   with). */
void ui_volume_control(void)
{
    struct sprite back;
    unsigned char vol[3];
    char buf[0x50];
    char voice;
    int y;
    int sel;
    char music;
    int i;
    struct ev e;
    char text;
    unsigned char v;
    char sound;
    int key;
    int n;

    draw_begin();
    interface_enter_fullscreen(0);
    draw_end();
    load_font(1);
    volume_items[0].on = music = music_enabled();
    volume_items[1].on = sound = sound_enabled();
    volume_items[2].on = voice = voice_enabled();
    volume_items[3].on = text = dialog_text_mode_get();
    volume_items[0].vol = vol[0] = music_volume();
    volume_items[1].vol = vol[1] = sound_volume();
    volume_items[2].vol = vol[2] = voice_volume();
    ui_draw_panel_title(dat_0a1110);
    back = sprite_init();
    capture_rect(&back, 0xD2, 0x78, 0x1AD, 0x117);
    sel = 0;
    do {
        draw_begin();
        draw_sprite(&back);
        y = 0x78;
        for (i = 0; i < sizeof volume_items / sizeof volume_items[0]; i++) {
            sprintf(buf, dat_0a112c, volume_items[i].label,
                    i < 4 ? (volume_items[i].on ? dat_0a1120 : dat_0a1124) : dat_0a1128);
            draw_text_shadowed((i != sel) + 0xE, 0xD2, y, buf);
            if (i < 3)
                ui_draw_slider(0x122, y + 1, 0x1A3, y + cursor_h - 1, volume_items[i].on,
                               volume_items[i].vol);
            y += cursor_h * 2;
        }
        draw_end();
        ui_get_event(0xF, &e);
        key = 0;
        switch (e.type) {
        case 1:
            key = e.key;
            break;
        case 2:
            if (sub_015ae0(e.pos, 0xD2, 0x78, 0x1AD, 0x117))
                sel = (e.pos.y + cursor_half_h - 0x78) / (cursor_h * 2);
            else
                sel = -1;
            break;
        case 4:
            if (sel >= 0 && sel < 3 && e.pos.x >= 0x122) {
                if (volume_items[sel].on) {
                    play_sfx(0xF23, 1, 0);
                    v = (e.pos.x - 0x122 < 0 ? 0 : e.pos.x - 0x122) < 0x7F
                        ? (e.pos.x - 0x122 < 0 ? 0 : e.pos.x - 0x122) : 0x7F;
                    switch (sel) {
                    case 0:
                        set_music_volume(volume_items[sel].vol = v);
                        break;
                    case 1:
                        set_sound_volume(volume_items[sel].vol = v);
                        break;
                    case 2:
                        set_voice_volume(volume_items[sel].vol = v);
                        break;
                    }
                }
            } else if (sub_015ae0(e.pos, 0xD2, 0x78, 0x1AD, 0x117) && e.key == 1) {
                play_sfx(0xF22, 1, 0);
                key = 0xD;
            } else {
                play_sfx(0xF22, 1, 0);
                key = 0x1B;
            }
            break;
        }
        switch (key) {
        case 0x1FF:
            save_screenshot_pcx();
            break;
        case 0x150:
            if (++sel >= sizeof volume_items / sizeof volume_items[0])
                sel = 0;
            break;
        case 0x148:
            if (--sel < 0)
                sel = 5;
            break;
        case 0x14B:
            if (sel <= 2 && volume_items[sel].on) {
                n = volume_items[sel].vol - 13;
                if (n < 0)
                    n = 0;
                volume_items[sel].vol = n;
                switch (sel) {
                case 0:
                    set_music_volume(volume_items[sel].vol);
                    break;
                case 1:
                    set_sound_volume(volume_items[sel].vol);
                    break;
                case 2:
                    set_voice_volume(volume_items[sel].vol);
                    break;
                }
            }
            break;
        case 0x14D:
            if (sel <= 2 && volume_items[sel].on) {
                n = volume_items[sel].vol + 13;
                if (n > 0x7F)
                    n = 0x7F;
                volume_items[sel].vol = n;
                switch (sel) {
                case 0:
                    set_music_volume(volume_items[sel].vol);
                    break;
                case 1:
                    set_sound_volume(volume_items[sel].vol);
                    break;
                case 2:
                    set_voice_volume(volume_items[sel].vol);
                    break;
                }
            }
            break;
        case 0xD:
            switch (sel) {
            case 0:
                music_enable(!volume_items[sel].on);
                volume_items[sel].on = music_enabled();
                break;
            case 1:
                sound_enable(!volume_items[sel].on);
                volume_items[sel].on = sound_enabled();
                break;
            case 2:
                voice_enable(!volume_items[sel].on);
                volume_items[sel].on = voice_enabled();
                break;
            case 3:
                dialog_text_mode_set(!volume_items[sel].on);
                volume_items[sel].on = dialog_text_mode_get();
                break;
            }
            if (sel < 4) {
                key = 0;
                break;
            }
            if (sel == 4)
                break;
            /* the cancel button: as Esc */
        case 0x1B:
            music_enable(music);
            sound_enable(sound);
            voice_enable(voice);
            dialog_text_mode_set(text);
            set_music_volume(vol[0]);
            set_sound_volume(vol[1]);
            set_voice_volume(vol[2]);
            break;
        }
    } while (key != 0x1B && key != 0xD);
    ui_erase_panel_title();
    draw_sprite(&back);
    sprite_free(&back);
    interface_leave_fullscreen();
}
