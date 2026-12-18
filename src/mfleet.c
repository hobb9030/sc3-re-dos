/* The fleet editor of HyperMelee, SC3.EXE 0x387D0-0x387DF: the side being edited. */
#include "mfleet.h"

int fleet_get_current_side(void)
{
    return melee_edit_side;
}
