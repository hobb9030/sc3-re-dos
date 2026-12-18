/* Battle sprites and the radar, SC3.EXE 0x3DFA0-0x3E0CF: the planet of the battle background picked
   at random, world coordinates on the radar (the arena wraps at 0x2710 units). */
#include "sprset.h"

void melee_battle_background_setup(void)
{
    int r;

    sprite_set_free_frames(&dat_0c1994[2]);
    r = melee_rand(1) % 99;
    dat_0c1994[2].pic1 = r + 0x1000B;
    dat_0c1994[2].pic2 = r + 0x650000;
    sprite_set_load_frames(&dat_0c1994[2]);
    if (dat_0c1210 != 100)
        melee_rescale_sprite_set(2, dat_0c1210);
}

int melee_world_to_screen_x(int x)
{
    if (x < dat_0c1988 * 0x10000 - 0x13880000)
        x += 0x27100000;
    else if (x > dat_0c1988 * 0x10000 + 0x13880000)
        x -= 0x27100000;
    return x - dat_0c1988 * 0x10000 + dat_0c198c / 2 * 0x10000;
}

int melee_world_to_screen_y(int y)
{
    if (y < dat_0c198a * 0x10000 - 0x13880000)
        y += 0x27100000;
    else if (y > dat_0c198a * 0x10000 + 0x13880000)
        y -= 0x27100000;
    return y - dat_0c198a * 0x10000 + dat_0c198c / 2 * 0x10000;
}
