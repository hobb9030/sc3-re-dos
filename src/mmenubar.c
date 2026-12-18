/* HyperMelee menu, SC3.EXE 0x31700-0x31B0F: melee_menubar_redraw - the whole menu bar: the
   starfield, the buttons (disabled ones greyed by pictures) and the scores of the two players
   (in the story game player 1 is the human's device). The background of the second score is
   `enabled ? 0 : -1` (xor/setne/dec; `(c != 0) - 1` gives setne/and/lea); the declaration
   order found by trying all 720 orders. */
#pragma pack(1)
struct ui_widget {                  /* 0x1D bytes */
    int x, y, h, w;                 /* +0x00 */
    char enabled;                   /* +0x10 */
    signed char color;              /* +0x11: fill */
    signed char hi, lo;             /* +0x12: frame colours */
    char f14;
    char *label;                    /* +0x15 */
    char *tooltip;                  /* +0x19 */
};

struct player_input {               /* 5 bytes */
    void *button_state;
    unsigned char kind;             /* 1-3 human, 4 remote, 5-7 computer */
};
#pragma pack()

extern struct ui_widget ui_button_bar[];
extern int ui_button_count;
extern struct player_input player_input[2];
extern unsigned char player_category[2];
extern short link_active;
extern char melee_menu_hidden;
extern unsigned char dat_0c15f7;
extern unsigned short melee_state;
extern short melee_device[2];
extern unsigned short melee_score[2];
extern char dat_0a8dd4[];

void push_draw_origin(int x, int y);
void pop_draw_origin(void);
void set_draw_origin(short x, short y);
int draw_picture_id(unsigned short id);
int player_category_icon(unsigned short p);
void melee_player_labels_setup(void);
char melee_player_choice_loop(unsigned short p, unsigned short sel, unsigned char flag);
void key_flush(void);
char get_draw_depth(void);
void draw_begin(void);
void draw_end(void);
int clear_screen(short color);
char interface_is_running(void);
void player1_button_state(void);
void sub_041c20(void);
void sub_041e20(void);
void melee_starfield_init(void);
void melee_starfield_free(void);
void melee_draw_starfield(short n);
void ui_tooltip_reset(void);
void set_clip_rect(short x1, short y1, short x2, short y2);
void reset_clip_rect(void);
void ui_widget_draw(short i, short color);
void *load_font(int n);
int set_text_outline_color(int c);
void set_text_colors(int fg, int bg);
void set_text_pos(int x, int y);
void draw_text(char *s);
int text_width(char *s);
int set_color(short c);
void fill_rect(int mode, int x1, int y1, int x2, int y2);
int sprintf(char *buf, char *fmt, ...);
void clear_palette(void);
void commit_palette(void);

char melee_player_submenu_draw(unsigned short p, unsigned short sel, unsigned char flag);

void melee_menubar_redraw(short sel)
{
    char buf[20];
    char depth, r;
    short i;
    int y, x;

    key_flush();
    depth = get_draw_depth();
    if (!depth)
        draw_begin();
    clear_screen(0);
    if (link_active) {
        ui_button_bar[0].enabled = 0;
        if (player_category[0]) {
            ui_button_bar[1].enabled = 0;
            ui_button_bar[2].enabled = 0;
            ui_button_bar[3].enabled = 0;
        }
    }
    if (interface_is_running()) {
        switch (player_input[0].kind) {
        case 1:
            player_input[0].button_state = player1_button_state;
            break;
        case 2:
            player_input[0].button_state = sub_041c20;
            break;
        case 3:
            player_input[0].button_state = sub_041e20;
            break;
        }
        ui_button_bar[0].enabled = 1;
        player_input[1].button_state = 0;
        player_input[1].kind = dat_0c15f7;
        player_category[1] = 1;
        ui_button_bar[5].enabled = 0;
        ui_button_bar[4].enabled = 0;
        ui_button_bar[9].enabled = 0;
        ui_button_bar[11].enabled = 0;
    }
    if (!melee_menu_hidden) {
        if (!melee_state)
            melee_starfield_init();
        ui_tooltip_reset();
        set_clip_rect(0, 0, 0x255, 0x1DF);
        melee_draw_starfield(0x19);
        reset_clip_rect();
        if (!melee_state) {
            melee_device[1] = -1;
            melee_device[0] = -1;
        }
        set_draw_origin(0, 0);
        draw_picture_id(3);
        for (i = 0; i < ui_button_count; i++)
            ui_widget_draw(i, ui_button_bar[i].enabled ? (i != sel ? 0x1E : 0xC) : 0x4C);
        if (!ui_button_bar[10].enabled) {
            push_draw_origin(ui_button_bar[10].x + 1, ui_button_bar[10].y + 1);
            draw_picture_id(0x25);
            pop_draw_origin();
        }
        if (!ui_button_bar[4].enabled) {
            push_draw_origin(ui_button_bar[4].x + 1, ui_button_bar[4].y + 1);
            draw_picture_id(0x27);
            pop_draw_origin();
        }
        if (!ui_button_bar[9].enabled) {
            push_draw_origin(ui_button_bar[9].x + 1, ui_button_bar[9].y + 1);
            draw_picture_id(0x29);
            pop_draw_origin();
        }
        melee_player_submenu_draw(0, 0, 1);
        melee_player_submenu_draw(1, 0, 1);
        load_font(2);
        set_text_outline_color(-1);
        set_text_colors(ui_button_bar[4].enabled ? 0xC : 7, (ui_button_bar[4].enabled != 0) - 1);
        sprintf(buf, dat_0a8dd4, melee_score[0]);
        set_text_pos(ui_button_bar[4].x + 0x22 - text_width(buf), ui_button_bar[4].y + 0x1C);
        if (ui_button_bar[4].enabled) {
            set_color(0);
            fill_rect(2, ui_button_bar[4].x + 0x10, ui_button_bar[4].y + 0x1A, ui_button_bar[4].x + 0x21,
                      ui_button_bar[4].y + 0x21);
        }
        draw_text(buf);
        set_text_colors(ui_button_bar[9].enabled ? 0xA : 7, ui_button_bar[9].enabled ? 0 : -1);
        sprintf(buf, dat_0a8dd4, melee_score[1]);
        set_text_pos(ui_button_bar[9].x + 0x22 - text_width(buf), ui_button_bar[9].y + 0x1C);
        if (ui_button_bar[9].enabled) {
            set_color(0);
            fill_rect(2, ui_button_bar[9].x + 0x10, ui_button_bar[9].y + 0x1A, ui_button_bar[9].x + 0x21,
                      ui_button_bar[9].y + 0x21);
        }
        draw_text(buf);
        r = interface_is_running();
        x = ui_button_bar[11].x + 1;
        y = ui_button_bar[11].y + 1;
        if (r) {
            push_draw_origin(x, y);
            draw_picture_id(0x2B);
            pop_draw_origin();
        } else if (melee_state) {
            push_draw_origin(x, y);
            draw_picture_id(0x2A);
            pop_draw_origin();
        }
        if (!melee_state)
            melee_starfield_free();
        clear_palette();
        draw_end();
        commit_palette();
    } else {
        draw_end();
    }
    if (depth)
        draw_begin();
}
