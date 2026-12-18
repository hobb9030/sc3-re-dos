/* GUI widgets of kind 5 (labels), draft: widget5_draw_one (0x277B0; the temporary n * 17 lands in
   eax where the original uses edi) - drawing a label - its background, the
   text or a number read through the pointer (int, short or char), left, centred or right.
   Tried (wave 3, 24.11): 52 -> 31 with `short x, y;` (set_text_pos(x + 2, y + 2)) and
   `int x1, y1, y2, x2;` (puts x/y in the original slots 0x10C/0x110). Left: n*17 temp in
   eax in two of the three itoa blocks and at the end (original edi/ebp), and an extra
   `mov edx, esi` before n*34. Tried: 48 declaration orders, `s = buf` before itoa,
   `s = itoa(...)`, permute.py 8 rounds - no gain. */
#pragma pack(1)
struct widget5 {                        /* 0x22 bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    void *text;                         /* +0x10 */
    unsigned short flags;               /* +0x14 */
    int color;                          /* +0x16 */
    int bg;                             /* +0x1A */
    int f1e;                            /* +0x1E */
};
#pragma pack()

extern struct widget5 dat_0e2820[100];
extern char gui_draw_enabled;                 /* drawing enabled */

char widget5_test_flags(int n, unsigned short f);
void draw_begin(void);
void draw_end(void);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
char *itoa(int value, char *buf, int radix);
void *load_font(int n);
int text_width(char *s);
void set_text_pos(int x, int y);
void set_text_colors(int fg, int bg);
void draw_text(char *s);

void widget5_draw_one(int n)
{
    char buf[256];
    int x1, y1, y2, x2;
    short x, y;
    char *s;

    s = 0;
    if (gui_draw_enabled && !widget5_test_flags(n, 1)) {
        x1 = dat_0e2820[n].x1;
        y1 = dat_0e2820[n].y1;
        y2 = dat_0e2820[n].y2;
        x2 = dat_0e2820[n].x2;
        draw_begin();
        set_color(dat_0e2820[n].bg);
        fill_rect(2, x1, y1, x2, y2);
        if (widget5_test_flags(n, 2))
            s = dat_0e2820[n].text;
        if (widget5_test_flags(n, 4)) {
            itoa(*(int *)dat_0e2820[n].text, buf, 10);
            s = buf;
        }
        if (widget5_test_flags(n, 8)) {
            itoa(*(short *)dat_0e2820[n].text, buf, 10);
            s = buf;
        }
        if (widget5_test_flags(n, 0x10)) {
            itoa(*(signed char *)dat_0e2820[n].text, buf, 10);
            s = buf;
        }
        if (s) {
            load_font(2);
            if (widget5_test_flags(n, 0x20)) {
                x = x1;
                y = y1;
            }
            if (widget5_test_flags(n, 0x40)) {
                x = (x1 + x2 - text_width(s)) / 2 - 2;
                y = y1;
            }
            if (widget5_test_flags(n, 0x80)) {
                x = x2 - text_width(s) - 4;
                y = y1;
            }
            set_text_pos(x + 2, y + 2);
            set_text_colors(dat_0e2820[n].color, dat_0e2820[n].bg);
            draw_text(s);
        }
        draw_end();
    }
}
