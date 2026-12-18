/* Player input, drafts: reading a joystick through port 0x201 (axis times measured with the
   PIT, interrupts off), the button bits of the joysticks and the mouse, polling both ships of
   a battle (a ship either has a control function or reads its pilot).
   joy1/joy2_button_state: the original loads cal and dead, adds them with lea into ecx and
   only then loads x (dead stays in edx for the else-if). Tried (rewrite round, 24.11):
   cal + dead / dead + cal, `sum > x` forms, three declaration orders, a dead local,
   lo/hi locals, (int)x, nested else - joy1 stays at 16 lines at best.
   Tried (wave 3, 24.11): joy_read 97 -> 61: pit_read_us was undeclared (now declared);
   `if (j != 0)` (j != 0 block first), `tx = ty = t0x = t0y = pit_read_us()`, y difference
   as `dy = t0y; if (ty > t0y) dy += 0xFFFF; dy -= ty;`. Left: the original keeps t0x in
   memory and a 0 in ecx for `cmp cl, j` (a free register); ours keeps t0x in edi. An
   `int z = 0; if (j != z)` local gives t0x memory (59) but is not kept; 24 declaration
   orders, ?: for x, permute.py 8 rounds - no gain.
   mouse_button_state 57 -> 16: returns int (`mov eax, ebx`), `short dy, y, x, dx;`,
   `(unsigned short)(unsigned char)mouse_buttons() & 1`, the y test as two `b |= 4`
   branches. Left: b|1 is precomputed in eax (ours ecx) and mouse_rel_x loaded into dl;
   five if/else shapes of the x test, `unsigned b`, permute.py 8 rounds - no gain.
   melee_poll_player_input 34 -> 13: `i = ... == net_melee_frame_sync ? 1 : 0` and
   `k = a->control(); melee_keys = k; r = k; a->keys = k;` (short k gives the [esp] spill).
   Left: a/r swapped in ebx/ecx; all 120 declaration orders, int/unsigned r, char/int k,
   inner-block k, chained forms, else-if shapes, permute.py 8 rounds - no gain.
   Near round (24.11): melee_poll_player_input 13 -> 3: `a = ships[0]; i = a->control == ... ? 1 : 0;`
   (a then wins ebx over r). Left: ships[0] goes to ebx and its control to esi (original: edx
   and ebx - with `b = ships[0]` the first load is right but a/r swap back, 13). Tried: r = 0
   in other places, a/b order, `(b = ships[0])->control`, `a = b = ships[0]`, 6 forms of the
   k/r stores x 4 heads (all 13), search.py --decls --split (120), permute.py 6 rounds. */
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

unsigned pit_read_us(void);
int sub_070ff0(void);
void sub_070ff5(int flags);
#pragma aux sub_070ff5 "*_" parm caller [];
int key_down(int scan);
int mouse_buttons(void);
int mouse_get_state(short *px, short *py);
void mouse_motion_delta(short *dx, short *dy);
void ship_ai_scan_targets(struct mship *s);
short net_melee_frame_sync(void);

unsigned joy_read(unsigned char j, unsigned short *px, unsigned short *py)
{
    int flags, i;
    unsigned short t0x, t0y, tx, ty;
    unsigned short dx, dy;
    unsigned char v;

    flags = sub_070ff0();
    tx = ty = t0x = t0y = pit_read_us();
    outp(0x201, 0);
    for (i = 0; i < 10000; i++) {
        v = inp(0x201);
        if (j != 0) {
            if (tx == t0x && !(v & 4))
                tx = pit_read_us();
            if (ty == t0y && !(v & 8))
                ty = pit_read_us();
        } else {
            if (tx == t0x && !(v & 1))
                tx = pit_read_us();
            if (ty == t0y && !(v & 2))
                ty = pit_read_us();
        }
        if (!(v & 0xF))
            break;
    }
    sub_070ff5(flags);
    dx = t0x;
    if (tx > t0x)
        dx = t0x + 0xFFFF;
    dx -= tx;
    dy = t0y;
    if (ty > t0y)
        dy += 0xFFFF;
    dy -= ty;
    *px = dx / 64;
    *py = dy / 64;
    if (*px == 0 || *px > 400)
        *px = joy_last_x[j];
    if (*py == 0 || *py > 400)
        *py = joy_last_y[j];
    joy_last_x[j] = *px;
    joy_last_y[j] = *py;
    return ~inp(0x201);
}

unsigned char joy1_button_state(void)
{
    unsigned short x, y;
    unsigned short f2, f1;
    unsigned bits;
    int b;

    bits = joy_read(0, &x, &y);
    f1 = bits & 0x10;
    f2 = bits & 0x20;
    b = 0;
    if (x < joy_dead[0] + joy_cal[0][2])
        b = 1;
    else if (x > joy_cal[0][0] - joy_dead[0])
        b = 2;
    if (y < joy_dead[1] + joy_cal[0][3])
        b |= 4;
    if (f1)
        b |= 8;
    if (f2)
        b |= 0x10;
    return b;
}

unsigned char joy2_button_state(void)
{
    unsigned short x, y;
    unsigned short f1, f2;
    unsigned bits;
    int b;

    bits = joy_read(1, &x, &y);
    f1 = bits & 0x40;
    f2 = bits & 0x80;
    b = 0;
    if (x < joy_cal[1][2] + joy_dead[0])
        b = 1;
    else if (x > joy_cal[1][0] - joy_dead[0])
        b = 2;
    if (y < joy_cal[1][3] + joy_dead[1])
        b |= 4;
    if (f1)
        b |= 8;
    if (f2)
        b |= 0x10;
    return b;
}

int mouse_button_state(void)
{
    short dy, y, x, dx;
    int b;

    mouse_left = (unsigned short)(unsigned char)mouse_buttons() & 1;
    mouse_right = (unsigned short)(unsigned char)mouse_buttons() & 2;
    mouse_get_state(&x, &y);
    b = 0;
    if (mouse_rel_y || mouse_rel_x)
        mouse_motion_delta(&dx, &dy);
    if (mouse_rel_y) {
        if (dy < -4)
            b |= 4;
    } else if (y < 0xA0)
        b |= 4;
    if (mouse_rel_x) {
        if (dx < -6)
            b |= 1;
        else if (dx > 6)
            b |= 2;
    } else {
        if (x < 0x50)
            b |= 1;
        else if (x > 0x230)
            b |= 2;
    }
    if (mouse_left)
        b |= 8;
    if (mouse_right)
        b |= 0x10;
    return b;
}

short melee_poll_player_input(struct mship **ships)
{
    unsigned short i;
    struct mship *a, *b;
    short r;
    short k;
    r = 0;
    a = ships[0];
    i = a->control == net_melee_frame_sync ? 1 : 0;
    a = ships[i];
    b = ships[1 - i];
    if (dat_0c282e && dat_0f84da)
        ship_ai_scan_targets(b);
    if (a->control) {
        k = a->control();
        melee_keys = k;
        r = k;
        a->keys = k;
    } else {
        ship_ai_scan_targets(a);
        melee_keys = a->keys;
    }
    if (dat_0c282e) {
        if (!dat_0f84da)
            ship_ai_scan_targets(b);
        if (b->control) {
            r = b->control();
            b->keys = r;
        }
    } else if (b->control) {
        r = b->control();
        b->keys = r;
    } else {
        ship_ai_scan_targets(b);
    }
    return r;
}
