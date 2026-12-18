/* Dialog of race slot 1, SC3.EXE 0x58380-0x585F0. */
#include "dialog.h"

extern short dat_0b4852;
extern char dat_0b4880, dat_0b488d, dat_0b4891, dat_0b489a, dat_0b489b, dat_0b48ab, dat_0b48ac;
extern int dat_0b4930;
void sub_0128c0(void);

unsigned short dialog_slot01_topic(void)
{
    unsigned short node = 0xFFFF;

    if (!planet_test_flag(0x1FD, 0x2000)) {
        if (dat_0b4852 == (short)0x1FD) {
            planet_set_flag(dat_0b4852, 0x2000, 1);
            node = 0x88;
        } else {
            node = 0x87;
        }
    } else if (encounter_is_none()) {
        if (dat_0b489a && !dat_0b489b)
            node = 0xD2D;
        else if (race_get_class(1))
            node = 0xB4;
        else if (dat_0b4880)
            node = 0x8F;
        else if (system_test_flag(0x5E, 4))
            node = 0x8D;
        else if (dat_0b4930)
            node = 0x8C;
        else
            node = 0x8B;
    }
    return node;
}

void dialog_slot01_choices(void)
{
    choice_set_selected(0x8036, 4, dat_0b488d);
    choice_set_selected(0x8036, 5, dat_0b48ac);
    choice_set_selected(0x8036, 6, object_is_absent(0x5E) && !race_get_class(1));
    choice_set_selected(0x803D, 2, dat_0b48ab);
    choice_set_selected(0x803D, 3, dat_0b48ac);
    choice_set_selected(0x803D, 4, dat_0b48ab);
    choice_set_selected(0x803D, 5, dat_0b48ab);
    choice_set_selected(0x803D, 6, dat_0b48ab);
}

void dialog_slot01_run(unsigned short node)
{
    dialog_slot01_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot01_topic() : node);
}

void sub_058570(void)
{
    race_set_class(1, 1);
}

void sub_058580(void)
{
    race_set_class(1, 0);
}

void sub_058590(void)
{
    queue_schedule_event(sub_0128c0, 1);
    system_set_flag(0x83, 1, 0);
    system_mark_visited(0x83);
}

void sub_0585c0(void)
{
    race_set_met(1);
}

void sub_0585d0(void)
{
    dat_0b4891 = 1;
}

void sub_0585e0(void)
{
    planet_mark_explored(0x1FD);
}
