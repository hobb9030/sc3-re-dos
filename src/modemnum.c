/* SC3.EXE 0x321C0-0x322FF: modem_draw_number_text. */
#pragma pack(1)
struct str7 {
    char s[7];
};

struct str9 {
    char s[9];
};

struct player_keys {
    int rot_left, rot_right, thrust, fire, special;
};
#pragma pack()

extern int cursor_w, cursor_h, cursor_half_h;
extern char *joy_prompts[3];
extern char joy_present[2];
extern char *key_names[];
extern short reserved_keys[7];
extern char *key_action_names[5];
extern struct player_keys player_keys[2];
extern int modem_mode;
extern char modem_number[];
extern char dat_0a8dd8[], dat_0a8dec[];
extern struct str7 dat_0a8de4, dat_0a8c40;
extern struct str9 dat_0a8df0;

void draw_begin(void);
void draw_end(void);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
int move_to(short x, short y);
int line_to(short x, short y);
void set_text_colors(int fg, int bg);
void set_text_pos(int x, int y);
void draw_text(char *s);
int text_width(char *s);
void reset_clip_rect(void);
void sub_041a60(unsigned char j, unsigned short *x, unsigned short *y);
int sprintf(char *buf, char *fmt, ...);
char *sub_0707fa(char *dst, char *src, unsigned n);

int player_key_binding_get(int k);

void modem_draw_number_text(unsigned short x1, unsigned short y1, unsigned short x2, unsigned short y2)
{
    char buf[32];
    unsigned short n;

    draw_begin();
    for (n = 1; n <= 31; n++) {
        sub_0707fa(buf, modem_number, n);
        buf[n] = 0;
        if (text_width(buf) > x2 - x1 - 6) {
            sub_0707fa(buf, modem_number, n - 1);
            buf[n - 1] = 0;
            break;
        }
    }
    set_color(modem_mode != 1 ? 7 : 0);
    fill_rect(2, x1 + 1, y1 + 1, x2 - 1, y2 - 1);
    if (modem_mode != 1) {
        set_text_colors(0xD5, -1);
        set_text_pos(x1 + 5, y1 + 4);
        draw_text(buf);
    }
    set_text_colors(modem_mode != 1 ? 0x4C : 0xF, -1);
    set_text_pos(x1 + 4, y1 + 3);
    draw_text(buf);
    reset_clip_rect();
    draw_end();
}
