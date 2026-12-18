/* HyperMelee setup drawing, SC3.EXE 0x31D40-0x31EE6 (part of the module of the main loop and
   the menus): a radio button with its
   label, moving the selection between two radio buttons, clearing the screen, resetting the
   calibration of a joystick. The circle (Bresenham, optionally filled with chords) is a
   draft in wip/radiowip.c. */

extern char joy_present[2];
extern short joy_cal[2][4];

int set_color(short c);
int move_to(short x, short y);
int line_to(short x, short y);
int put_pixel(short x, short y, short c);
void set_text_colors(int fg, int bg);
void set_text_pos(int x, int y);
void draw_text(char *s);
void draw_begin(void);
void draw_end(void);
int clear_screen(short color);

void melee_draw_circle(int mode, int cx, int cy, int r, short fill, short color);

void melee_radio_option_draw(char *s, unsigned short x, unsigned short y, short on, short sel)
{
    melee_draw_circle(2, x, y, 4, 0, 8);
    set_text_colors(0xD5, -1);
    set_text_pos(x + 12, y - 2);
    draw_text(s);
    set_text_pos(x + 11, y - 3);
    if (on) {
        set_text_colors(sel ? 0xC : 0x1E, -1);
        melee_draw_circle(2, x, y, 2, 15, 15);
    } else {
        set_text_colors(0x1E, -1);
    }
    draw_text(s);
}

void melee_radio_pair_redraw(char *a, char *b, unsigned short x1, unsigned short y1, unsigned short x2,
                             unsigned short y2)
{
    draw_begin();
    melee_radio_option_draw(a, x1, y1, 1, 1);
    melee_radio_option_draw(b, x2, y2, 0, 1);
    draw_end();
}

void melee_clear_screen(void)
{
    draw_begin();
    clear_screen(0);
    draw_end();
}

void joystick_reset_calibration(unsigned char j)
{
    joy_present[j] = 0;
    if (j) {
        joy_cal[1][0] = 0;
        joy_cal[1][1] = 0;
        joy_cal[1][2] = 10000;
        joy_cal[1][3] = 10000;
    } else {
        joy_cal[0][0] = 0;
        joy_cal[0][1] = 0;
        joy_cal[0][2] = 10000;
        joy_cal[0][3] = 10000;
    }
}
