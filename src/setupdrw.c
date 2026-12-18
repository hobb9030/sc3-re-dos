/* HyperMelee device setup drawing, SC3.EXE 0x32300-0x3282F (part of the module of the main loop
   and the menus): the modem number box, the key bindings of a player (get; set unless the key is
   reserved; the list of the five actions with their keys, the selected one highlighted). The
   calibration prompt and readout are in joycal.c; the modem number text and the axis labels are
   a draft in wip/setupwip.c. */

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

void modem_draw_number_text(unsigned short x1, unsigned short y1, unsigned short x2, unsigned short y2);

void modem_draw_number_box(unsigned short x1, unsigned short y1, unsigned short x2, unsigned short y2)
{
    char buf[60];

    draw_begin();
    set_color(modem_mode != 1 ? 7 : 0);
    fill_rect(2, x1 + 1, y1 + 1, x2 - 1, y2 - 1);
    set_color(15);
    move_to(x1, y2);
    line_to(x2, y2);
    line_to(x2, y1);
    set_color(8);
    line_to(x1, y1);
    line_to(x1, y2);
    set_text_colors(0xD5, -1);
    set_text_pos(x2 + 9, y1 + 4);
    *(struct str7 *)buf = dat_0a8de4;
    draw_text(buf);
    set_text_colors(modem_mode != 1 ? 0x4C : 0x1E, -1);
    set_text_pos(x2 + 8, y1 + 3);
    draw_text(buf);
    modem_draw_number_text(x1, y1, x2, y2);
    draw_end();
}

int player_key_binding_get(int k)
{
    switch (k) {
    case 0:
    case 5:
        return player_keys[k / 5].rot_left;
    case 1:
    case 6:
        return player_keys[k / 5].rot_right;
    case 2:
    case 7:
        return player_keys[k / 5].thrust;
    case 3:
    case 8:
        return player_keys[k / 5].fire;
    case 4:
    case 9:
        return player_keys[k / 5].special;
    }
    return -1;
}

char player_key_binding_set(unsigned short p, int key, int which)
{
    int i;

    for (i = 0; i < 7; i++)
        if (key == reserved_keys[i])
            return 0;
    switch (which) {
    case 0:
        player_keys[p].rot_left = key;
        return 1;
    case 1:
        player_keys[p].rot_right = key;
        return 1;
    case 2:
        player_keys[p].thrust = key;
        return 1;
    case 3:
        player_keys[p].fire = key;
        return 1;
    case 4:
        player_keys[p].special = key;
        return 1;
    }
    return 1;
}

void player_key_bindings_draw(unsigned short player, unsigned short sel, unsigned short x1, unsigned short y1,
                              unsigned short x2, unsigned short y2)
{
    char buf[80];
    int i;

    draw_begin();
    for (i = 0; i < 5; i++) {
        set_color(7);
        fill_rect(2, (x2 - x1) / 2 + x1, y1 + 14 + (i + 1) * (cursor_h + cursor_half_h), x2 - 14,
                  cursor_h + (y1 + 14 + (i + 1) * (cursor_h + cursor_half_h)));
        set_text_colors(0xD5, -1);
        set_text_pos(x1 + 15, 15 + y1 + (cursor_h + cursor_half_h) * (i + 1));
        draw_text(key_action_names[i]);
        set_text_colors(sel == i ? 0xC : 0x1E, -1);
        set_text_pos(x1 + 14, 14 + y1 + (cursor_h + cursor_half_h) * (i + 1));
        draw_text(key_action_names[i]);
        sprintf(buf, dat_0a8dec, key_names[player_key_binding_get(player * 5 + i)]);
        set_text_colors(0xD5, -1);
        set_text_pos(x2 - 13 - text_width(buf), y1 + 15 + (i + 1) * (cursor_h + cursor_half_h));
        draw_text(buf);
        set_text_colors(sel == i ? 0xC : 0x1E, -1);
        set_text_pos(x2 - 14 - text_width(buf), 14 + y1 + (cursor_h + cursor_half_h) * (i + 1));
        draw_text(buf);
    }
    draw_end();
}
