/* Player input, SC3.EXE 0x41D60-0x41E1F: the button bits of the two keyboard players (1 left,
   2 right, 4 thrust, 8 fire, 16 special). */
#include <conio.h>

#pragma pack(1)
struct player_keys {
    int rot_left, rot_right, thrust, fire, special;
};

struct mship {
    char pad[0x16];
    signed char keys;               /* +0x16 */
    char pad17[0x28];
    short (*control)(void);         /* +0x3F */
};
#pragma pack()

extern struct player_keys player_keys[2];
extern unsigned short joy_dead[2];
extern unsigned short joy_cal[2][4];
extern unsigned short joy_last_x[2], joy_last_y[2];
extern char mouse_rel_y, mouse_rel_x;
extern short mouse_left, mouse_right;
extern char dat_0c282e;
extern short dat_0f84da, melee_keys;

int sub_070ff0(void);
void sub_070ff5(int flags);
#pragma aux sub_070ff5 "*_" parm caller [];
int key_down(int scan);
int mouse_buttons(void);
int mouse_get_state(short *px, short *py);
void mouse_motion_delta(short *dx, short *dy);
void ship_ai_scan_targets(struct mship *s);
short net_melee_frame_sync(void);

int player1_button_state(void)
{
    int b;

    b = 0;
    if (key_down(player_keys[0].rot_left))
        b = 1;
    if (key_down(player_keys[0].rot_right))
        b |= 2;
    if (key_down(player_keys[0].thrust))
        b |= 4;
    if (key_down(player_keys[0].fire))
        b |= 8;
    if (key_down(player_keys[0].special))
        b |= 0x10;
    return b;
}

int player2_button_state(void)
{
    int b;

    b = 0;
    if (key_down(player_keys[1].rot_left))
        b = 1;
    if (key_down(player_keys[1].rot_right))
        b |= 2;
    if (key_down(player_keys[1].thrust))
        b |= 4;
    if (key_down(player_keys[1].fire))
        b |= 8;
    if (key_down(player_keys[1].special))
        b |= 0x10;
    return b;
}
