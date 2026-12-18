/* HyperMelee joystick calibration drawing, SC3.EXE 0x31EF0-0x321BF (part of the module of the
   main loop and the menus): the calibration prompt (shadowed text above the bottom of the box),
   the readout of the stick position and the calibration - while the stick is not calibrated the
   range grows to every position read; the position is mapped into the box by that range (the
   middle while the range is empty). */

extern int cursor_w, cursor_h;
extern char *joy_prompts[3];
extern char joy_present[2];
extern char dat_0a8dd8[];

void draw_begin(void);
void draw_end(void);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
void set_text_colors(int fg, int bg);
void set_text_pos(int x, int y);
void draw_text(char *s);
int text_width(char *s);
void sub_041a60(unsigned char j, unsigned short *x, unsigned short *y);
int sprintf(char *buf, char *fmt, ...);

void joystick_draw_calibration_prompt(unsigned short msg, unsigned short x1, unsigned short y1, unsigned short x2,
                                      unsigned short y2)
{
    int yb, y;

    draw_begin();
    set_color(7);
    yb = y2;
    y = yb - 20;
    fill_rect(2, x1 + 1, y - cursor_h, x2 - 1, y);
    set_text_colors(0xD5, -1);
    set_text_pos((x1 + 1) + (x2 - x1 - text_width(joy_prompts[msg])) / 2, yb - 19 - cursor_h);
    draw_text(joy_prompts[msg]);
    set_text_colors(0xC, -1);
    set_text_pos((x2 - x1 - text_width(joy_prompts[msg])) / 2 + x1, y - cursor_h);
    draw_text(joy_prompts[msg]);
    draw_end();
}

void joystick_draw_readout_and_calibrate(unsigned char j, unsigned short x1, unsigned short y1, unsigned short x2,
                                         unsigned short y2, unsigned short *minx, unsigned short *miny,
                                         unsigned short *maxx, unsigned short *maxy, short *px, short *py)
{
    char buf[60];
    unsigned short ax, ay;

    sub_041a60(j, &ax, &ay);
    sprintf(buf, dat_0a8dd8, ax, ay);
    set_text_colors(0xD5, 7);
    set_text_pos((x1 + x2) / 2 - cursor_w * 3, y1 + cursor_h);
    draw_text(buf);
    if (!joy_present[j]) {
        if (ax <= *minx)
            *minx = ax;
        if (ax >= *maxx)
            *maxx = ax;
        if (ay <= *miny)
            *miny = ay;
        if (ay >= *maxy)
            *maxy = ay;
    }
    if (*maxx <= *minx)
        *px = (x1 + x2) / 2;
    else
        *px = x1 + (x2 - x1) * (ax - *minx) / (*maxx - *minx);
    if (*maxy <= *miny)
        *py = (y1 + y2) / 2;
    else
        *py = y1 + (y2 - y1) * (ay - *miny) / (*maxy - *miny);
}
