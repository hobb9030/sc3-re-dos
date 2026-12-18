/* Main menu, draft: ui_main_menu_setup (SC3.EXE 0x30840-0x3090F): the
   five buttons (HyperMelee, new game, load, credits, quit; "load" is disabled without a saved
   game), drawing the menu, the category of a player's input device.
   ui_main_menu_setup: the five tooltip pointers go to ebx/ecx/esi/edi/ebp in the original
   (ecx saved), wcc386 picks esi/edi/ebp/eax/edx. Tried (rewrite round, 24.11): returning
   the char of any_save_file_exists (char/int result, via enabled) - worse; permute.py
   8 rounds - no change.
   Tried (near round, 24.11): short/int/unsigned i, tooltips in reverse order (registers follow
   the order: last store gets esi), `[i = 0]`, the loop in its own block, explicit return,
   if/else form, char/int result kept in eax (eax blocked, then edx/ebx), five pointer locals,
   a widget pointer - still esi/edi/ebp/eax/edx (13 lines). */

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

void ui_main_menu_setup(void)
{
    unsigned short i;

    ui_button_count = 5;
    for (i = 0; i < 5; i++) {
        ui_button_bar[i].x = 0x259;
        ui_button_bar[i].w = 0x24;
        ui_button_bar[i].h = 0x24;
        ui_button_bar[i].label = dat_0a8c58;
        ui_button_bar[i].tooltip = dat_0a8c58;
        ui_button_bar[i].lo = 8;
        ui_button_bar[i].enabled = 1;
        ui_button_bar[i].y = i * 0x26 + 0x121;
        ui_button_bar[i].color = 7;
        ui_button_bar[i].hi = 15;
    }
    if (!any_save_file_exists())
        ui_button_bar[2].enabled = 0;
    ui_button_bar[0].tooltip = dat_0a8c5c;
    ui_button_bar[1].tooltip = dat_0a8c68;
    ui_button_bar[2].tooltip = dat_0a8c78;
    ui_button_bar[3].tooltip = dat_0a8c84;
    ui_button_bar[4].tooltip = dat_0a8c8c;
}

