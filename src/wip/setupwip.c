/* HyperMelee device setup drawing, drafts (SC3.EXE 0x321C0-0x322FF, 0x32830-0x329DF) (part of the
   module of the main loop and the menus): the text of the modem number (cut to the box), the
   axis labels of a joystick.
   modem_draw_number_text matches (rewrite round, 24.11): the third parameter of sub_0707fa
   (strncpy) is unsigned (size_t) - the U2->U4 conversion of n is not the CSE of the int
   index buf[n], so n stays in ecx with its own zero extension for the call.
   joystick_axis_setup: 106 -> 38 lines. The first half uses copies tx = x + 13, ty = y + 26
   (memory) and a new variable for ty + (cursor_h + cursor_half_h); the second half changes
   the parameters in place (y += 26; x += 13) - then x and y stay in ebx/ecx over the first
   half as in the original. Left: in the second half the original keeps y in a stack slot,
   x in ecx and mode2 in ebx (we: y ecx, x ebx, mode2 esi); slots of tx/ty swapped.
   Tried (rewrite round, 24.11): tx1/ty1/tx2/ty2 (51), all their declaration orders, block
   scope, int types, every mix of copy / in-place / new variable per half (joy_v3..v7 in
   build/v/w1), permute.py 8 rounds (no gain). */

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

void joystick_axis_setup(unsigned short mode2, unsigned short mode1, unsigned short x, unsigned short y)
{
    unsigned short tx;
    char buf[60];
    unsigned short ty;
    unsigned short ny;

    draw_begin();
    ty = y + 26;
    tx = x + 13;
    if (mode1 == 0) {
        *(struct str7 *)buf = dat_0a8c40;
        set_text_colors(0xD5, -1);
        set_text_pos(tx + 1, ty + 1);
        draw_text(buf);
        set_text_colors(0x1E, -1);
        set_text_pos(tx, ty);
        draw_text(buf);
    } else if (mode1 == 1) {
        *(struct str9 *)buf = dat_0a8df0;
        ny = ty + (cursor_h + cursor_half_h);
        set_text_colors(0xD5, -1);
        set_text_pos(tx + 1, ny + 1);
        draw_text(buf);
        set_text_colors(0x1E, -1);
        set_text_pos(tx, ny);
        draw_text(buf);
    }
    y += 26;
    x += 13;
    if (mode2 == 0) {
        *(struct str7 *)buf = dat_0a8c40;
        set_text_colors(0xD5, -1);
        set_text_pos(x + 1, y + 1);
        draw_text(buf);
        set_text_colors(0xC, -1);
        set_text_pos(x, y);
        draw_text(buf);
    } else if (mode2 == 1) {
        *(struct str9 *)buf = dat_0a8df0;
        y = y + (cursor_h + cursor_half_h);
        set_text_colors(0xD5, -1);
        set_text_pos(x + 1, y + 1);
        draw_text(buf);
        set_text_colors(0xC, -1);
        set_text_pos(x, y);
        draw_text(buf);
    }
    draw_end();
}
