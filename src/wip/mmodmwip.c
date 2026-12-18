/* The HyperMelee device setup, SC3.EXE 0x329E0-0x330AF: modem_serial_settings_dialog - moving
   the highlight between the three fields of the modem settings (0 "Baud rate", 1 "Comm Port
   number", 2 the dial number box) of a dialog at (x, y) with right edge x2: field old is redrawn
   normal (colour 0x1E), field cur highlighted (colour 0xC). */
#pragma pack(1)
struct text10 {
    char s[10];
};
struct text17 {
    char s[17];
};
#pragma pack()

extern int cursor_h, cursor_half_h;
extern struct text10 dat_0a8dfc;    /* "Baud rate" */
extern struct text17 dat_0a8e08;    /* "Comm Port number" */

void draw_begin(void);
void draw_end(void);
int set_color(short c);
void fill_rect(short mode, short x1, short y1, short x2, short y2);
int text_width(char *s);
void set_text_pos(int x, int y);
void set_text_colors(int fg, int bg);
void draw_text(char *s);

void modem_serial_settings_dialog(unsigned short cur, short old, unsigned short x, unsigned short y, unsigned short x2)
{
    char buf[56];

    draw_begin();
    if (old == 0) {
        set_color(0xD5);
        fill_rect(1, x + 6, y + 0x2A - cursor_h, x2 - 4, y + 0x2D + cursor_h + cursor_half_h + 0xB);
        set_color(0x1E);
        fill_rect(1, x + 5, y + 0x29 - cursor_h, x2 - 5, y + 0x2D + cursor_h + cursor_half_h + 0xA);
        *(struct text10 *)buf = dat_0a8dfc;
        set_color(7);
        fill_rect(2, x + 0xB, y + 0x2C - cursor_h * 2, text_width(buf) + x + 0x15, y + 0x2C - cursor_h);
        set_text_colors(0xD5, -1);
        set_text_pos(x + 0x11, y + 0x2D - cursor_h - cursor_half_h);
        draw_text(buf);
        set_text_colors(0x1E, -1);
        set_text_pos(x + 0x10, y + 0x2C - cursor_h - cursor_half_h);
        draw_text(buf);
    } else if (old == 1) {
        set_color(0xD5);
        fill_rect(1, x + 6, y - cursor_h + 0x66, x2 - 4, y + 0x74);
        set_color(0x1E);
        fill_rect(1, x + 5, y - cursor_h + 0x65, x2 - 5, y + 0x73);
        set_color(7);
        *(struct text17 *)buf = dat_0a8e08;
        fill_rect(2, x + 0xB, y + 0x2C - cursor_h * 2 + 0x3C, text_width(buf) + x + 0x15, y + 0x2C - cursor_h + 0x3C);
        set_text_colors(0xD5, -1);
        set_text_pos(x + 0x11, y - cursor_h - cursor_half_h + 0x69);
        draw_text(buf);
        set_text_colors(0x1E, -1);
        set_text_pos(x + 0x10, y + 0x2C - cursor_h - cursor_half_h + 0x3C);
        draw_text(buf);
    } else if (old == 2) {
        set_color(0xD5);
        fill_rect(1, x + 6, y - cursor_h + 0x90, x2 - 4, y + 0x9E + cursor_h + cursor_half_h);
        set_color(0x1E);
        fill_rect(1, x + 5, y - cursor_h + 0x8F, x2 - 5, cursor_h + cursor_half_h + y + 0x9D);
    }
    if (cur == 0) {
        set_color(0xD5);
        fill_rect(1, x + 6, y + 0x2A - cursor_h, x2 - 4, y + 0x2D + cursor_h + cursor_half_h + 0xB);
        set_color(0xC);
        fill_rect(1, x + 5, y + 0x29 - cursor_h, x2 - 5, y + 0x2D + cursor_h + cursor_half_h + 0xA);
        *(struct text10 *)buf = dat_0a8dfc;
        set_color(7);
        fill_rect(2, x + 0xB, y + 0x2C - cursor_h * 2, text_width(buf) + x + 0x15, y + 0x2C - cursor_h);
        set_text_colors(0xD5, -1);
        set_text_pos(x + 0x11, y + 0x2D - cursor_h - cursor_half_h);
        draw_text(buf);
        set_text_colors(0xC, -1);
        set_text_pos(x + 0x10, y + 0x2C - cursor_h - cursor_half_h);
        draw_text(buf);
    } else if (cur == 1) {
        set_color(0xD5);
        fill_rect(1, x + 6, y - cursor_h + 0x66, x2 - 4, y + 0x74);
        set_color(0xC);
        fill_rect(1, x + 5, y - cursor_h + 0x65, x2 - 5, y + 0x73);
        set_color(7);
        *(struct text17 *)buf = dat_0a8e08;
        fill_rect(2, x + 0xB, y + 0x2C - cursor_h * 2 + 0x3C, text_width(buf) + x + 0x15, y + 0x2C - cursor_h + 0x3C);
        set_text_colors(0xD5, -1);
        set_text_pos(x + 0x11, y - cursor_h - cursor_half_h + 0x69);
        draw_text(buf);
        set_text_colors(0xC, -1);
        set_text_pos(x + 0x10, y + 0x2C - cursor_h - cursor_half_h + 0x3C);
        draw_text(buf);
    } else if (cur == 2) {
        set_color(0xD5);
        fill_rect(1, x + 6, y - cursor_h + 0x90, x2 - 4, y + 0x9E + cursor_h + cursor_half_h);
        set_color(0xC);
        fill_rect(1, x + 5, y - cursor_h + 0x8F, x2 - 5, y + 0x9D + cursor_h + cursor_half_h);
    }
    draw_end();
}
