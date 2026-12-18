/* Draft: melee_draw_circle (SC3.EXE 0x31B10-0x31D3C; the stack slots of the strength-reduced
   coordinates are in another order) (part of the module of the main loop and
   the menus): a circle (Bresenham, optionally filled with chords), a radio button with its
   label, moving the selection between two radio buttons, clearing the screen, resetting the
   calibration of a joystick.
   48 -> 39 lines, only stack slots differ (the induction variables cx+-x, cy+-y of the loop,
   x, mode and the 4*x temp). Tried (rewrite round, 24.11): both operand orders of all 8
   coordinate sums (only cx + x and cy + y matter: `x + cx`, `y + cy` gave 42 -> 39 with
   `int y, x, d`), all 6 declaration orders x for/while x 3 forms of the d update x 3 orders
   of the initialisation (432 variants), 512 more (flips x 2 declaration orders), permute.py
   8 rounds (no gain). Behaviour checked (equiv.py, 99% coverage). */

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

void melee_draw_circle(int mode, int cx, int cy, int r, short fill, short color)
{
    int y, x, d;

    y = r;
    d = 3 - 2 * r;
    x = 0;
    set_color(fill);
    while (x <= y) {
        if (mode == 2) {
            move_to(x + cx, y + cy);
            line_to(x + cx, cy - y);
            move_to(cx - x, y + cy);
            line_to(cx - x, cy - y);
            move_to(cx + y, cy + x);
            line_to(cx + y, cy - x);
            move_to(cx - y, cy + x);
            line_to(cx - y, cy - x);
        }
        put_pixel(x + cx, y + cy, color);
        put_pixel(x + cx, cy - y, color);
        put_pixel(cx - x, y + cy, color);
        put_pixel(cx - x, cy - y, color);
        put_pixel(cx + y, cy + x, color);
        put_pixel(cx + y, cy - x, color);
        put_pixel(cx - y, cy + x, color);
        put_pixel(cx - y, cy - x, color);
        if (d < 0) {
            d = d + 4 * x + 6;
        } else {
            d = d + 4 * (x - y) + 10;
            y--;
        }
        x++;
    }
}

