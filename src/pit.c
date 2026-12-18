/* Player input, SC3.EXE 0x41A10-0x41A5F: the PIT channel 0 counter (timing of the joystick
   axes). The rest of the input module (0x41A10-0x41FC5) is in joybtn.c, keybtn.c and
   wip/inputwip.c. */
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

unsigned pit_read_us(void)
{
    unsigned short t;

    outp(0x43, 0);
    t = (unsigned char)inp(0x40);
    t |= (unsigned char)inp(0x40) << 8;
    return t * 1000u / 182;
}
