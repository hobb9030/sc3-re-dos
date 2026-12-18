/* HyperMelee menu, SC3.EXE 0x316A0-0x316FF (part of the module of the main loop and the
   menus): the submenu of a player (category icon, labels, choice loop). The redraw of the whole
   menu is a draft in wip/mmnuwip.c. */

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

char melee_player_submenu_draw(unsigned short p, unsigned short sel, unsigned char flag)
{
    push_draw_origin(0x25A, p ? 0xCC : 5);
    draw_picture_id(player_category_icon(p));
    pop_draw_origin();
    melee_player_labels_setup();
    return melee_player_choice_loop(p, sel, flag);
}
