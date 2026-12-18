/* Encounters, SC3.EXE 0x2CB90-0x2CBFF: first contact with a colony, the dialog with the
   race of a fleet that is not the player's. */
#include "fleet.h"

void first_contact_colony(struct fleet_colony *c)
{
    encounter_fleet = -1;
    race_dialog_start(c->side, 0xFFFF);
    planet_set_flag(orbit_planet, 2, 1);
}

void encounter_start_dialog(int n)
{
    if ((char)fleet_get_side(n)) {
        encounter_fleet = n;
        race_dialog_start(fleet_get_ship_race(n), 0xFFFF);
    }
}
