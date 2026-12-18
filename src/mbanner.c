/* Melee, SC3.EXE 0x40320-0x4047F: melee_message_banner - a framed line of text over the play
   area. The left edge of the text `0x140 - w` is written out each time, not kept in a local (a
   local x took the stack slot of r; the compiler's own common subexpression gets the original
   slot). */
extern int cursor_h;

void draw_begin(void);
void draw_end(void);
void *load_font(int n);
int text_width(char *s);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
int move_to(short x, short y);
int line_to(short x, short y);
int put_pixel(short x, short y, short c);
void set_text_colors(int fg, int bg);
void set_text_pos(int x, int y);
void draw_text(char *s);

void melee_message_banner(unsigned short color, char *s)
{
    int w;
    int l;
    int top;
    int r;
    int bottom;

    if (!*s)
        return;
    draw_begin();
    load_font(1);
    w = text_width(s);
    set_color(0x27);
    w /= 2;
    l = 0x140 - w - 7;
    r = w + 0x147;
    top = 0xEA;
    bottom = cursor_h + 0xF1;
    fill_rect(2, 0x140 - w - 5, 0xEC, w + 0x145, cursor_h + 0xEF);
    set_color(8);
    fill_rect(1, l, 0xEA, w + 0x146, bottom - 1);
    set_color(0xF);
    move_to(l + 1, bottom - 2);
    line_to(l + 1, top + 1);
    line_to(r - 1, top + 1);
    put_pixel(l + 1, bottom - 1, 7);
    put_pixel(r - 1, top + 1, 7);
    set_text_colors(color, -1);
    set_text_pos(0x140 - w, 0xF0);
    draw_text(s);
    draw_end();
}
