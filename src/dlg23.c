/* Dialog of race slot 23, SC3.EXE 0x5E610-0x5E950. */
#include "dialog.h"

extern short dat_0b4852, dat_0b4856;
extern char dat_0b488c, dat_0b488d, dat_0b4892, dat_0b4899, dat_0b48c9, dat_0b48ce, dat_0b48f3, dat_0b4902,
            dat_0b491d;
extern int dat_0b4930;

unsigned short dialog_slot23_topic(void)
{
    unsigned short node = 0xFFFF;

    if (race_get_class(23)) {
        node = 0xA80;
    } else if (!planet_test_flag(0x90, 0x2000)) {
        planet_mark_explored(0x90);
        if (dat_0b4852 == (short)0x90) {
            planet_set_flag(0x90, 0x2000, 1);
            node = 0xA3E;
        } else {
            node = 0xA3D;
        }
    } else if (encounter_is_none()) {
        if (race_test_flag(23, 2)) {
            race_set_flag(23, 2, 0);
            node = 0xA7C;
        } else if (dat_0b4930 && !choice_is_asked(0xA43, 0)) {
            node = 0xA43;
        } else if (race_test_flag(0, 1) && !choice_is_asked(0xA48, 0)) {
            node = 0xA48;
        } else {
            node = 0xA42;
        }
    }
    return node;
}

void dialog_slot23_choices(void)
{
    choice_set_selected(0x8450, 3, dat_0b488d);
    choice_set_selected(0x8450, 4, dat_0b48f3);
    choice_set_selected(0x8450, 5, dat_0b491d);
    choice_set_selected(0x8450, 6, dat_0b4892);
    choice_set_selected(0x8450, 7, dat_0b48ce && dat_0b4902 && !dat_0b488c && !choice_is_asked(0x8450, 7));
    choice_set_selected(0x8450, 9, object_is_absent(0x5E) && !race_get_class(23));
    choice_set_selected(0x8450, 8, object_is_absent(0x49) && !choice_is_asked(0x8450, 8));
}

void dialog_slot23_run(unsigned short node)
{
    dialog_slot23_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot23_topic() : node);
}

void sub_05e870(void)
{
    dat_0b4856 = 0;
}

void sub_05e880(unsigned short list, unsigned short item)
{
    if (item == (unsigned short)1) {
        choice_set_selected(list, 2, 1);
        choice_set_selected(list, 3, 1);
    }
}

void sub_05e8c0(void)
{
    dat_0b4892 = 1;
}

void sub_05e8d0(void)
{
    dat_0b4892 = 0;
}

void sub_05e8e0(void)
{
    object_consume(0x4C);
}

void sub_05e8f0(void)
{
    race_set_class(23, 1);
}

void sub_05e910(void)
{
    dat_0b48c9 = 1;
}

void sub_05e920(void)
{
    race_set_class(23, 0);
}

void sub_05e930(void)
{
    dat_0b4899 = 1;
}

void sub_05e940(void)
{
    race_set_met(23);
}
