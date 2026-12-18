/* Dialog of race slot 15 (race 14), SC3.EXE 0x5C3E0-0x5C990. */
#include "dialog.h"

extern short dat_0b4852;
extern char dat_0b489a, dat_0b48de, dat_0b48df, dat_0b48e0, dat_0b48e1, dat_0b48e2, dat_0b48e3, dat_0b48e4,
            dat_0b48e5, dat_0b48e6;
void sub_012500(void);

unsigned short dialog_slot15_topic(void)
{
    if (!race_test_flag(14, 8)) {
        race_set_flag(14, 8, 1);
        return 0x604;
    }
    if (!dat_0b48e4)
        return 0x608;
    if (!dat_0b48e5)
        return 0x613;
    if (!object_is_absent(0x63) && !dat_0b48e3) {
        if (race_test_flag(14, 4))
            return 0x618;
        return 0x615;
    }
    if (object_is_absent(0x63)) {
        if (dat_0b4852 == (short)0x3EA && dat_0b48e0) {
            if (encounter_is_active())
                return 0x677;
            return 0x622;
        }
        if (race_test_flag(14, 4))
            return 0x620;
        return 0x616;
    }
    if (encounter_is_active())
        return 0x677;
    if (object_is_absent(0x5E))
        return 0x67B;
    return 0x676;
}

void dialog_slot15_choices(void)
{
    choice_set_selected(0x82E5, 0, object_is_absent(0x5A) && dat_0b48df);
    choice_set_selected(0x82E5, 10, object_is_absent(0x41) && !choice_is_asked(0x82E5, 10));
    choice_set_selected(0x82E5, 11, object_is_absent(0x4F) && !choice_is_asked(0x82E5, 11));
    choice_set_selected(0x82E5, 12, object_is_absent(0x4E) && !choice_is_asked(0x82E5, 12));
    choice_set_selected(0x82E5, 13, dat_0b489a && !object_test_flag(0x4B, 4));
    choice_set_selected(0x82D8, 2, dat_0b48e2);
    choice_set_selected(0x8306, 0, 1);
    choice_set_selected(0x8306, 1, 1);
    choice_set_selected(0x8306, 2, 0);
    choice_set_selected(0x8308, 1, object_test_flag(0x5A, 4) && !object_is_absent(0x5A) && object_is_absent(0x5E)
                        && !race_is_met(14));
    choice_set_selected(0x8308, 2, object_test_flag(0x5A, 4) && !object_is_absent(0x5A) && object_is_absent(0x5E)
                        && !race_is_met(14));
}

void dialog_slot15_run(unsigned short node)
{
    dialog_slot15_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot15_topic() : node);
}

void sub_05c740(void)
{
    object_consume(0x4B);
    dat_0b48df = 1;
}

void sub_05c760(void)
{
    dat_0b48e6 = 1;
    queue_schedule_event(sub_012500, 0x14);
}

void sub_05c780(void)
{
    dat_0b48e1 = 1;
}

void sub_05c790(void)
{
    dat_0b48de = 1;
}

void sub_05c7a0(void)
{
    dat_0b48e5 = 1;
    object_set_flag(0x63, 0x10, 1);
    digsite_set_flag(digsite_find_by_planet(0x66), 1, 0);
}

void sub_05c7e0(void)
{
    object_mark_used(0x63);
    dat_0b48e3 = 1;
}

void sub_05c800(void)
{
    dat_0b48e0 = 1;
    planet_mark_explored(0x3EA);
}

void sub_05c850(unsigned short list, unsigned short item)
{
    switch (item) {
    case 1:
        choice_set_selected(list, 2, 1);
        choice_set_selected(list, item, 0);
        break;
    case 2:
        choice_set_selected(list, 4, 1);
        choice_set_selected(list, item, 0);
        break;
    case 4:
        choice_set_selected(list, 9, 1);
        choice_set_selected(list, item, 0);
        break;
    case 3:
        choice_set_selected(list, 5, 1);
        choice_set_selected(list, item, 0);
        break;
    case 5:
        choice_set_selected(list, 6, 1);
        choice_set_selected(list, item, 0);
        break;
    case 6:
        choice_set_selected(list, 7, 1);
        choice_set_selected(list, item, 0);
        break;
    case 7:
        choice_set_selected(list, 8, 1);
        choice_set_selected(list, item, 0);
        break;
    case 14:
        break;
    }
}

void sub_05c900(void)
{
    object_mark_used(0x5A);
}

void sub_05c910(unsigned short list, unsigned short item)
{
    if (item != (unsigned short)3) {
        choice_set_selected(list, item, 0);
        if (choice_is_asked(list, 0) && choice_is_asked(list, 1))
            choice_set_selected(list, 2, 1);
    }
}

void sub_05c960(void)
{
    race_set_met(14);
}

void sub_05c970(void)
{
    dat_0b48e4 = 1;
}

void sub_05c980(void)
{
    dat_0b48e2 = 1;
}
