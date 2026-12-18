/* Dialog of race slots 5 and 16, SC3.EXE 0x5C990-0x5CF30. */
#include "dialog.h"

extern short dat_0b4852, dialog_race_char;
extern char dat_0b4880, dat_0b488d, dat_0b4891, dat_0b48e7, dat_0b48e8, dat_0b48e9, dat_0b48ea, dat_0b48f0,
            dat_0b491e, dat_0b491f;
extern unsigned dat_0b48ec;
extern unsigned short dat_0dbba0[3];
char colonies_side5_all_flagged(void);
void sub_029f90(int n);
void sub_0116c0(void);
void sub_0117b0(void);

unsigned short dialog_slot05_16_topic(void)
{
    unsigned short node = 0xFFFF;

    if (!planet_test_flag(0x22D, 0x2000)) {
        planet_mark_explored(0x22D);
        if (dat_0b4852 != (short)0x22D) {
            node = 0x67D;
        } else {
            planet_set_flag(dat_0b4852, 0x2000, 1);
            node = 0x67E;
        }
    } else if (dialog_race_char == (short)7) {
        if (encounter_is_none()) {
            if (!colony_get_side(dat_0b4852))
                node = 0x6B6;
            else
                node = 0x6D1;
        } else if (!race_get_class(7)) {
            node = 0x6C8;
        } else {
            node = 0x6D5;
        }
    } else if (encounter_is_none()) {
        if (dat_0b48e9) {
            switch (dat_0b48ec) {
            case 0:
                node = 0x697;
                break;
            case 1:
                node = 0x69A;
                break;
            case 2:
            default:
                node = 0x69E;
            }
            dat_0b48e9 = 0;
            dat_0b48ea = 1;
            dat_0b48ec++;
        } else if (race_get_class(15)) {
            node = 0x6CC;
        } else if (fleet_has_ship_of_race(0, 7)) {
            node = 0x6B4;
        } else {
            node = 0x682;
        }
    } else if (race_get_class(15)) {
        node = 0x6D0;
    }
    return node;
}

void dialog_slot05_16_choices(void)
{
    choice_set_selected(0x830E, 4, dat_0b488d);
    choice_set_selected(0x830E, 3, dat_0b4891);
    choice_set_selected(0x830E, 5, dat_0b491f);
    choice_set_selected(0x830E, 6, dat_0b48e7);
    choice_set_selected(0x830E, 7, !queue_is_scheduled(sub_0117b0) && !choice_is_asked(0x6AB, 0));
    choice_set_selected(0x830E, 7, dat_0b491e);
    choice_set_selected(0x8325, 0, 1);
    choice_set_selected(0x8325, 1, 1);
    choice_set_selected(0x8325, 2, 1);
    choice_set_selected(0x8325, 3, 1);
    choice_set_selected(0x8325, 4, dat_0b488d);
    choice_set_selected(0x8325, 5, object_is_absent(0x5E) && !race_is_met(7));
    choice_set_selected(0x8327, 0, 1);
    choice_set_selected(0x8327, 1, dat_0b4880);
    choice_set_selected(0x8328, 3, object_is_absent(0x58) && object_test_flag(0x58, 0x40));
    choice_set_selected(0x8329, 4, object_is_absent(0x58) && object_test_flag(0x58, 0x40));
}

void dialog_slot05_16_run(unsigned short node)
{
    dialog_slot05_16_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot05_16_topic() : node);
}

void sub_05cd10(void)
{
    race_set_class(7, 0);
    queue_schedule_event(sub_0116c0, 1);
}

void sub_05cd30(void)
{
    race_set_class(7, 2);
    queue_schedule_event(sub_0116c0, 1);
}

int sub_05cd60(void)
{
    switch (dat_0b48ec) {
    case 0:
        return 0x69A;
    case 1:
        return 0x697;
    case 2:
    default:
        return 0x69E;
    }
}

unsigned short sub_05cd90(void)
{
    return dat_0dbba0[sub_06171c() % 3];
}

void sub_05cdb0(unsigned short list, unsigned short item)
{
    if (item == (unsigned short)2) {
        choice_set_selected(list, item, 0);
        choice_set_selected(list, 3, 1);
    }
}

void sub_05cde0(void)
{
    dat_0b48e7 = 1;
}

void sub_05cdf0(void)
{
    dat_0b48e8 = 1;
}

void sub_05ce00(void)
{
    queue_schedule_event(sub_0117b0, 2);
}

void sub_05ce20(void)
{
    race_set_class(15, 2);
}

void sub_05ce40(unsigned short list, unsigned short item)
{
    if (item == (unsigned short)3) {
        choice_set_selected(list, item, 0);
        choice_set_selected(list, 4, 1);
        choice_set_selected(list, 5, 1);
    }
}

void sub_05ce90(void)
{
    dat_0b48f0 = 1;
}

void sub_05cea0(unsigned short list, unsigned short item)
{
    if (item != (unsigned short)6)
        choice_set_selected(list, item, 0);
}

void sub_05cec0(void)
{
    race_set_met(7);
}

void sub_05ced0(unsigned short list, unsigned short item)
{
    if (item != (unsigned short)2)
        choice_set_selected(list, item, 0);
}

int sub_05cef0(void)
{
    return colonies_side5_all_flagged() ? 0x6D3 : 0x6D2;
}

void sub_05cf10(void)
{
    race_set_class(7, 0);
}

void sub_05cf20(void)
{
    sub_029f90(1);
}
