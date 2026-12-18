/* Main menu, SC3.EXE 0x30910-0x30A0F (part of the module of the main loop and the menus): the
   five buttons (HyperMelee, new game, load, credits, quit; "load" is disabled without a saved
   game; ui_main_menu_setup is a draft in wip/menuwip.c), drawing the menu, the category of a player's input device. */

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
extern char dat_0a8c58[], dat_0a8c5c[], dat_0a8c68[], dat_0a8c78[], dat_0a8c84[], dat_0a8c8c[];

char any_save_file_exists(void);
void draw_begin(void);
int clear_screen(short color);
int draw_picture_id(unsigned id);
void set_draw_origin(short x, short y);
void push_draw_origin(int x, int y);
void pop_draw_origin(void);
void set_palette(unsigned char *pal);
void draw_end(void);
extern unsigned char palette_lut[768];
void ui_widget_draw(short i, short color);

void ui_main_menu_setup(void);

void ui_main_menu_draw(short sel)
{
    short i;

    draw_begin();
    clear_screen(0);
    set_draw_origin(0, 0);
    draw_picture_id(1);
    draw_picture_id(2);
    ui_main_menu_setup();
    for (i = 0; i < ui_button_count; i++)
        ui_widget_draw(i, ui_button_bar[i].enabled ? (i != sel ? 0x1E : 0xC) : 0x4C);
    if (!ui_button_bar[2].enabled) {
        push_draw_origin(ui_button_bar[2].x + 1, ui_button_bar[2].y + 1);
        draw_picture_id(0x23);
        pop_draw_origin();
    }
    set_palette(palette_lut);
    draw_end();
}

char player_category_from_device(unsigned short p)
{
    switch (player_input[p].kind) {
    case 5:
    case 6:
    case 7:
        return 1;
    case 4:
        return 2;
    case 1:
    case 2:
    case 3:
        return 0;
    }
    return 0;
}
