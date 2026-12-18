/* The fleet editor of HyperMelee, SC3.EXE 0x392F0-0x3939F: adding a ship of a class to the
   fleet being edited. */
#include "mfleet.h"

void fleet_roster_add_ship(unsigned short cls)
{
    play_sfx(0xF1E, 1, 0);
    fleet_draw_ship_slot(1, -1, cls, melee_player[melee_edit_side][0]);
    melee_names[melee_edit_side][melee_player[melee_edit_side][0]] = cls;
    melee_player[melee_edit_side][1 + cls]++;
    melee_player[melee_edit_side][0]++;
    melee_score[melee_edit_side] += melee_class_info[cls].cost;
}
