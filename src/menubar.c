/* HyperMelee menu bar, SC3.EXE 0x30ED0-0x3104F (part of the module of the main loop and the
   menus): the icon of a player's category, the labels of the player buttons by category
   (human: keyboard/joystick/mouse, computer: standard/good/awesome, remote: modem/network/
   serial). The 12 buttons of the right column (melee_menubar_setup) are a draft in
   wip/menubarwip.c. */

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

int player_category_icon(unsigned short p)
{
    switch (player_category[p]) {
    case 0:
        return 0xB;
    case 1:
        return 0xC;
    case 2:
        return 0xD;
    }
    return 0;
}

char *melee_no_button_label(void)
{
    return 0;
}

void melee_player_labels_setup(void)
{
    unsigned short i, b;

    for (i = 0; i < 2; i++) {
        b = i ? 5 : 0;
        switch (player_category[i]) {
        case 0:
            ui_button_bar[b].tooltip = dat_0a8ca0;
            ui_button_bar[b + 1].tooltip = dat_0a8cb0;
            ui_button_bar[b + 2].tooltip = dat_0a8cc4;
            ui_button_bar[b + 3].tooltip = dat_0a8cd8;
            break;
        case 1:
            ui_button_bar[b].tooltip = dat_0a8ce8;
            ui_button_bar[b + 1].tooltip = dat_0a8cf8;
            ui_button_bar[b + 2].tooltip = dat_0a8d10;
            ui_button_bar[b + 3].tooltip = dat_0a8d24;
            break;
        case 2:
            ui_button_bar[b].tooltip = dat_0a8d3c;
            ui_button_bar[b + 1].tooltip = dat_0a8d4c;
            ui_button_bar[b + 2].tooltip = dat_0a8d58;
            ui_button_bar[b + 3].tooltip = dat_0a8d68;
            break;
        }
    }
}
