/* HyperMelee menu bar, draft: melee_menubar_setup (SC3.EXE 0x31050-0x311EF; the original keeps
   0x259 in ecx and the byte constants in cl/ch/dl/dh) (part of the module of the main loop and the
   menus): the icon of a player's category, the labels of the player buttons by category
   (human: keyboard/joystick/mouse, computer: standard/good/awesome, remote: modem/network/
   serial), the 12 buttons of the right column. */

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

struct menubar_rows {
    unsigned short y[12];
};
#pragma pack()

extern struct ui_widget ui_button_bar[];
extern int ui_button_count;
extern struct player_input player_input[2];
extern unsigned char player_category[2];
extern unsigned short melee_state;
extern short dat_0c1690, dat_0c1692;
extern char dat_0c15ee;
extern struct menubar_rows menubar_rows;
extern char dat_0a8c58[], dat_0a8c8c[], dat_0a8ca0[], dat_0a8cb0[], dat_0a8cc4[], dat_0a8cd8[], dat_0a8ce8[],
    dat_0a8cf8[], dat_0a8d10[], dat_0a8d24[], dat_0a8d3c[], dat_0a8d4c[], dat_0a8d58[], dat_0a8d68[],
    dat_0a8d74[], dat_0a8d88[], dat_0a8d9c[], dat_0a8da4[], dat_0a8dac[], dat_0a8dc0[];

char interface_is_running(void);

void melee_player_labels_setup(void);

void melee_menubar_setup(void)
{
    struct menubar_rows rows;
    unsigned short i;

    rows = menubar_rows;
    ui_button_count = 12;
    for (i = 0; i < 12; i++) {
        ui_button_bar[i].x = 0x259;
        ui_button_bar[i].w = 0x24;
        ui_button_bar[i].h = 0x24;
        ui_button_bar[i].label = dat_0a8c58;
        ui_button_bar[i].tooltip = dat_0a8c58;
        ui_button_bar[i].y = rows.y[i];
        ui_button_bar[i].color = 7;
        ui_button_bar[i].hi = 15;
        ui_button_bar[i].lo = 8;
        ui_button_bar[i].enabled = 1;
    }
    ui_button_bar[0].tooltip = dat_0a8d74;
    ui_button_bar[5].tooltip = dat_0a8d88;
    ui_button_bar[10].tooltip = dat_0a8d9c;
    ui_button_bar[11].tooltip = melee_state ? dat_0a8da4 : dat_0a8c8c;
    ui_button_bar[4].tooltip = dat_0a8dac;
    ui_button_bar[9].tooltip = dat_0a8dc0;
    melee_player_labels_setup();
    if ((!dat_0c1690 && (player_input[0].kind == (unsigned char)1 || player_input[0].kind == (unsigned char)2
                         || player_input[0].kind == (unsigned char)3)
         || !dat_0c1692 && (player_input[1].kind == (unsigned char)1 || player_input[1].kind == (unsigned char)2
                            || player_input[1].kind == (unsigned char)3))
        && !interface_is_running())
        ui_button_bar[10].enabled = 0;
    ui_button_bar[4].enabled = dat_0c15ee;
    ui_button_bar[9].enabled = player_input[1].kind == (unsigned char)4 ? 0 : dat_0c15ee;
    ui_button_bar[3].enabled = player_input[1].kind != (unsigned char)3 || player_category[0] ? (char)1 : (char)0;
    ui_button_bar[8].enabled = player_input[0].kind != (unsigned char)3 || player_category[1] ? (char)1 : (char)0;
}
