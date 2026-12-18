/* Dialog of race slot 14 (race 24), SC3.EXE 0x5E950-0x5ECE0. */
#include "dialog.h"

extern short dat_0b4852;
extern char dat_0b488d, dat_0b4891, dat_0b4920;

unsigned short dialog_slot14_topic(void)
{
    unsigned short node = 0xFFFF;

    if (!planet_test_flag(0x398, 0x2000)) {
        planet_mark_explored(0x398);
        if (dat_0b4852 != (short)0x398) {
            node = 0xA84;
        } else {
            planet_set_flag(dat_0b4852, 0x2000, 1);
            node = 0xA85;
        }
    } else if (encounter_is_none()) {
        if (race_test_flag(24, 2)) {
            race_set_flag(24, 2, 0);
            node = 0xB10;
        } else {
            node = 0xA91;
        }
    }
    return node;
}

void dialog_slot14_choices(void)
{
    choice_set_selected(0x8469, 0, 1);
    choice_set_selected(0x8469, 1, 1);
    choice_set_selected(0x8469, 2, race_test_flag(12, 1));
    choice_set_selected(0x8469, 3, race_test_flag(12, 1));
    choice_set_selected(0x8469, 4, object_is_absent(0x5E) && !race_is_met(24));
    choice_set_selected(0x846C, 0, 1);
    choice_set_selected(0x846C, 1, 1);
    choice_set_selected(0x846D, 0, 1);
    choice_set_selected(0x846E, 0, 1);
    choice_set_selected(0x8470, 0, 1);
    choice_set_selected(0x8472, 0, 1);
    choice_set_selected(0x8474, 0, 1);
    choice_set_selected(0x8477, 0, 1);
    choice_set_selected(0x8479, 0, 1);
    choice_set_selected(0x8479, 1, 1);
}

void dialog_slot14_run(unsigned short node)
{
    dialog_slot14_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot14_topic() : node);
}

void sub_05eb70(unsigned short list, unsigned short item)
{
    if (item != (unsigned short)5)
        choice_set_selected(list, item, 0);
}

void sub_05eb90(unsigned short list, unsigned short item)
{
    if (item <= (unsigned short)1)
        choice_set_selected(list, item, 0);
}

void sub_05ebb0(unsigned short list, unsigned short item)
{
    if (item == 0)
        choice_set_selected(list, item, 0);
}

void sub_05ebd0(unsigned short list, unsigned short item)
{
    if (item == 0)
        choice_set_selected(list, item, 0);
}

void sub_05ebf0(unsigned short list, unsigned short item)
{
    if (item == 0)
        choice_set_selected(list, item, 0);
}

void sub_05ec10(unsigned short list, unsigned short item)
{
    if (item == 0)
        choice_set_selected(list, item, 0);
}

void sub_05ec30(unsigned short list, unsigned short item)
{
    if (item == 0)
        choice_set_selected(list, item, 0);
}

void sub_05ec50(unsigned short list, unsigned short item)
{
    if (item == 0)
        choice_set_selected(list, item, 0);
}

void sub_05ec70(unsigned short list, unsigned short item)
{
    if (item <= (unsigned short)1)
        choice_set_selected(list, item, 0);
}

void sub_05ec90(void)
{
    race_set_met(24);
}

int sub_05eca0(void)
{
    return 0xFFFF;
}

void sub_05ecb0(void)
{
    dat_0b4920 = 1;
}

void sub_05ecc0(void)
{
    dat_0b4891 = 1;
}

void sub_05ecd0(void)
{
    dat_0b488d = 1;
}
