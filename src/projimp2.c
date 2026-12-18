/* Weapons and projectiles (see projimp.c), SC3.EXE 0x4A3D0-0x4A3DF: sub_04a3d0 (the crew of a
   ship by its level). */
#include "mship.h"

int sub_04a3d0(char full)
{
    if (full)
        return 12;
    return 6;
}
