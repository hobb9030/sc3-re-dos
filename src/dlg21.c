/* Dialog of race slot 21 (race 20), SC3.EXE 0x5DC70-0x5DE40. */
#include "dialog.h"

extern short dat_0b4850, dat_0b4852, dat_0b4856;
extern char dat_0b4908, dat_0b4909;

unsigned short dialog_slot21_topic(void)
{
    unsigned short node = 0xFFFF;

    if (fleet_get_ship_race(encounter_get_fleet()) == (char)0x15) {
        if (!object_is_absent(0x53))
            node = 0x992;
    } else if (!race_test_flag(20, 8)) {
        node = 0x8E9;
        race_set_flag(20, 8, 1);
    } else if (fleet_get_ship_race(encounter_get_fleet()) == (char)0x14 && dat_0b4852 == (short)0x3F0) {
        node = 0x9AE;
    } else if (encounter_is_active() && dat_0b4850 != (short)0x83) {
        node = 0x991;
    }
    return node;
}

void dialog_slot21_choices(void)
{
    choice_set_selected(0x8422, 1, object_is_absent(0x5E) && !race_is_met(20));
}

void dialog_slot21_run(unsigned short node)
{
    dialog_slot21_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot21_topic() : node);
}

void sub_05dd90(void)
{
    dat_0b4856 = 0xD;
    dialog_end_game_over();
}

void sub_05dda0(unsigned short list, unsigned short item)
{
    if (item == (unsigned short)6)
        choice_set_selected(list, item, 0);
}

void sub_05ddc0(unsigned short list, unsigned short item)
{
    if (item == (unsigned short)1)
        choice_set_selected(list, item, 0);
}

void sub_05dde0(void)
{
    dat_0b4856 = 0xC;
}

void sub_05ddf0(unsigned short list, unsigned short item)
{
    if (item == (unsigned short)1)
        choice_set_selected(list, item, 0);
}

void sub_05de10(void)
{
    race_set_met(20);
}

void sub_05de20(void)
{
    dat_0b4909 = 1;
}

void sub_05de30(void)
{
    dat_0b4908 = 1;
}
