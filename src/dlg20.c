/* Dialog of race slot 20 (race 19), SC3.EXE 0x5D930-0x5DC70. */
#include "dialog.h"

extern short dat_0b4852;
extern char dat_0b488d, dat_0b4896, dat_0b4900, dat_0b4901, dat_0b4902, dat_0b4903, dat_0b4923, dat_0b4925;
extern int dat_0b48fc;
void sub_011960(void);
void sub_0119a0(void);
int sub_05dbb0(void);

unsigned short dialog_slot20_topic(void)
{
    unsigned short node = 0xFFFF;

    if (dat_0b48fc != 0 && !dat_0b4902)
        dat_0b4902 = 1;
    if (!planet_test_flag(0x7A, 0x2000)) {
        planet_mark_explored(0x7A);
        if (dat_0b4852 == (short)0x7A) {
            planet_set_flag(dat_0b4852, 0x2000, 1);
            node = 0x87D;
        } else {
            node = 0x87C;
        }
    } else if (encounter_is_none()) {
        if (dat_0b48fc == 0) {
            node = sub_05dbb0();
        } else if (dat_0b48fc == 1 && !dat_0b4900) {
            if (!dat_0b4925) {
                sub_011960();
                queue_schedule_event(sub_0119a0, 1);
            }
            node = 0x8CB;
        } else if (!dat_0b4900) {
            node = 0x8D8;
        } else if (object_is_absent(0x5E) && !race_is_met(19)) {
            node = 0x8E5;
        } else {
            node = 0x8DA;
        }
    }
    return node;
}

void dialog_slot20_choices(void)
{
    choice_set_selected(0x83B4, 2, dat_0b488d);
    choice_set_selected(0x83B4, 3, dat_0b4896 && !choice_is_asked(0x83B4, 3));
    choice_set_selected(0x83B4, 4, object_is_absent(0x4D) && !object_test_flag(0x4D, dat_0b4923 != 0));
    choice_set_selected(0x83C5, 1, race_test_flag(6, 1));
    choice_set_selected(0x83C7, 1, dat_0b488d);
    choice_set_selected(0x83C7, 2, !dat_0b4903);
    choice_set_selected(0x83C7, 3, dat_0b4903);
}

void dialog_slot20_run(unsigned short node)
{
    dialog_slot20_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot20_topic() : node);
}

int sub_05db80(void)
{
    if (race_test_flag(19, 1))
        return 0x89D;
    return 0x89B;
}

int sub_05dbb0(void)
{
    return choice_is_asked(0x895, 0) ? 0x896 : 0x895;
}

void sub_05dbd0(unsigned short list, unsigned short item)
{
    if (item == (unsigned short)1)
        choice_set_selected(list, item, 0);
}

void sub_05dbf0(void)
{
    if (!dat_0b4925)
        sub_011960();
}

void sub_05dc00(void)
{
    dat_0b4901 = 1;
}

void sub_05dc10(unsigned short list, unsigned short item)
{
    if (item == 0)
        choice_set_selected(list, item, 0);
}

void sub_05dc30(void)
{
    dat_0b4903 = 1;
}

void sub_05dc40(void)
{
    race_set_met(19);
}

int sub_05dc50(void)
{
    if (choice_is_asked(0x8DB, 0))
        return 0x898;
    return 0x8DB;
}
