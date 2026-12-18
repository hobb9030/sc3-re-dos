/* Dialog of race slot 0, SC3.EXE 0x57FF0-0x58378. */
#include "dialog.h"

extern short dat_0b4856;
extern char dat_0b488d, dat_0b488e, dat_0b4896, dat_0b4898, dat_0b48c8;
void sub_011ee0(void);

unsigned short dialog_slot00_topic(void)
{
    return 0x84;
}

void sub_058000(void)
{
    choice_set_selected(0x800E, 0, !race_test_flag(6, 1));
    choice_set_selected(0x800E, 1, race_test_flag(6, 1) || dat_0b48c8);
    choice_set_selected(0x800E, 2, race_test_flag(6, 1) || dat_0b48c8);
    choice_set_selected(0x800E, 3, dat_0b48c8);
    choice_set_selected(0x8014, 2, !object_test_flag(0x4D, 4));
    choice_set_selected(0x8016, 4, dat_0b4896);
    choice_set_selected(0x801F, 0, !dat_0b488e);
    choice_set_selected(0x801F, 0, dat_0b488e);
    choice_set_selected(0x8001, 9, system_test_flag(0x5A, 4));
}

void dialog_slot00_run(unsigned short node)
{
    sub_058000();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot00_topic() : node);
}

void sub_058170(unsigned short list, unsigned short item)
{
    switch (item) {
    case 0:
        choice_set_selected(list, 2, 1);
        break;
    case 2:
        choice_set_selected(list, 7, 1);
        break;
    case 1:
        choice_set_selected(list, 3, 1);
        break;
    case 3:
        choice_set_selected(list, 6, 1);
        break;
    case 4:
        choice_set_selected(list, 5, 1);
        break;
    }
    if (choice_is_asked(list, 7) && choice_is_asked(list, 6) && choice_is_asked(list, 5)
        && !choice_is_asked(list, 8))
        choice_set_selected(list, 8, 1);
    if (item != (unsigned short)9)
        choice_set_selected(list, item, 0);
}

void sub_058250(unsigned short list, unsigned short item)
{
    if (item == (unsigned short)2) {
        choice_set_selected(list, 3, 1);
        choice_set_selected(list, item, 0);
    }
}

void sub_058290(void)
{
    system_set_flag(0x5A, 1, 0);
    system_mark_visited(0x5A);
    planet_mark_explored(0x2BE);
    queue_schedule_event(sub_011ee0, 0);
}

void sub_0582d0(void)
{
}

void sub_0582e0(void)
{
    dat_0b4896 = 1;
}

void sub_0582f0(unsigned short list, unsigned short item)
{
    switch (item) {
    case 3:
        choice_set_selected(list, 4, 1);
        break;
    case 4:
        choice_set_selected(list, item, 0);
        choice_set_selected(list, 5, 1);
        break;
    }
}

void sub_058340(void)
{
    dat_0b488e = 1;
}

void sub_058350(void)
{
    dat_0b4856 = 5;
}

void sub_058360(void)
{
    dat_0b488d = 1;
}

void sub_058370(void)
{
    dat_0b4898 = 1;
}
