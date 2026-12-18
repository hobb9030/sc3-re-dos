/* Dialog of race slot 7 (race 6), SC3.EXE 0x59570-0x599F0. */
#include "dialog.h"

extern short dat_0b4856;
extern char dat_0b4881, dat_0b488d, dat_0b489c, dat_0b48a1, dat_0b48c8, dat_0b48c9, dat_0b48ca, dat_0b48cb,
            dat_0b48cd, dat_0b48ce, dat_0b4900, dat_0b4901;
extern struct voice_map dat_0dba48[7];

unsigned short dialog_slot07_topic(void)
{
    unsigned short node = 0xFFFF;

    if (!race_test_flag(6, 8)) {
        race_set_flag(6, 8, 1);
        node = 0x320;
    } else if (!dat_0b48cd) {
        node = 0x321;
    } else if (dat_0b4900) {
        if (!dat_0b48a1)
            node = 0x323;
        else
            node = 0x324;
    } else if (encounter_is_none()) {
        node = 0x322;
    }
    return node;
}

short dialog_slot07_voice(unsigned short node, unsigned short item)
{
    long i;

    for (i = 0; i < 7; i++)
        if (dat_0dba48[i].node == node)
            return dat_0dba48[i].voice;
    return choice_is_valid(node, item);
}

void dialog_slot07_choices(void)
{
    choice_set_selected(0x8194, 2, dat_0b48cd);
    choice_set_selected(0x8194, 3, dat_0b48ca);
    choice_set_selected(0x8194, 4, dat_0b48cd);
    choice_set_selected(0x81A1, 3, dat_0b489c);
    choice_set_selected(0x81A1, 4, dat_0b488d);
    choice_set_selected(0x81A1, 5, !choice_is_asked(0x81A1, 5) && dat_0b48c9);
    choice_set_selected(0x81A1, 6, dat_0b48ce && !object_test_flag(0x4C, 4));
    choice_set_selected(0x81A1, 7, object_is_absent(0x4C));
    choice_set_selected(0x81A1, 2, choice_is_asked(0x33, 0));
    choice_set_selected(0x819D, 2, !choice_is_asked(0x819D, 2));
    choice_set_selected(0x81D7, 0, dat_0b4901);
    choice_set_selected(0x81D7, 1, !dat_0b4901);
    choice_set_selected(0x81F0, 1, race_test_flag(0x10, 1) && !choice_is_asked(0x81F0, 1));
    choice_set_selected(0x81F0, 2, object_is_absent(0x5E) && !race_is_met(6));
    choice_set_selected(0x81C5, 2, dat_0b48c9);
    choice_set_selected(0x81C6, 2, dat_0b48c9);
    choice_set_selected(0x81C7, 1, dat_0b48c9);
    choice_set_selected(0x81CA, 2, dat_0b48c9);
}

void dialog_slot07_run(unsigned short node)
{
    dialog_slot07_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot07_topic() : node);
}

void sub_0598c0(void)
{
    dat_0b48cd = 1;
}

void sub_0598d0(unsigned short list, unsigned short item)
{
    switch (item) {
    case 2:
    case 8:
        break;
    default:
        choice_set_selected(list, item, 0);
    }
}

void sub_059900(void)
{
    dat_0b48ca = 1;
    planet_mark_explored(0x5C);
}

void sub_059920(unsigned short list, unsigned short item)
{
    switch (item) {
    case 0:
    case 2:
        break;
    default:
        choice_set_selected(list, item, 0);
    }
}

void sub_059940(void)
{
    dat_0b4856 = 0xB;
    dialog_end_game_over();
}

void sub_059950(void)
{
    dat_0b48c8 = 1;
}

void sub_059960(void)
{
    dat_0b48a1 = 1;
}

void sub_059970(void)
{
    dat_0b48cb = 1;
}

void sub_059980(unsigned short list, unsigned short item)
{
    if (item == (unsigned short)1)
        choice_set_selected(list, item, 0);
}

void sub_0599a0(void)
{
    race_set_class(6, 0);
}

void sub_0599b0(void)
{
    race_set_met(6);
}

int sub_0599c0(void)
{
    if (choice_is_asked(0x33C, 0))
        return 0x33E;
    return 0x33C;
}

void sub_0599e0(void)
{
    dat_0b4881 = 1;
}
