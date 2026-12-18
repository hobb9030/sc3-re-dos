/* Dialog of race slot 24 (race 25), SC3.EXE 0x5ECE0-0x5F280. */
#include "dialog.h"

extern short dat_0b4852;
extern char dat_0b4887, dat_0b4888, dat_0b488d, dat_0b4891, dat_0b491c, dat_0b491e, dat_0b4921, dat_0b4922,
            dat_0b4923;
void sub_011910(void);

unsigned short dialog_slot24_topic(void)
{
    unsigned short node = 0xFFFF;

    if (!planet_test_flag(0x18C, 0x2000)) {
        planet_mark_explored(0x18C);
        if (dat_0b4852 == (short)0x18C) {
            node = 0xB33;
            planet_set_flag(dat_0b4852, 0x2000, 1);
        } else {
            node = 0xB68;
        }
    } else if (encounter_is_none()) {
        if (race_test_flag(25, 2)) {
            race_set_flag(25, 2, 0);
            if (dat_0b4888 && dat_0b491e) {
                if (race_get_class(7) == (char)2 && !race_get_class(25))
                    node = 0xB9D;
                else if (!dat_0b4922)
                    node = 0xB9B;
            } else {
                node = 0xB69;
            }
        } else if (dat_0b4888 && !dat_0b4887) {
            node = 0xB7B;
        } else if (object_test_flag(0x4D, 0x80)) {
            node = 0xB3C;
        } else {
            node = 0xB3E;
        }
    }
    return node;
}

void dialog_slot24_choices(void)
{
    choice_set_selected(0x8495, 4, dat_0b488d);
    choice_set_selected(0x8495, 5, object_is_absent(0x5E));
    choice_set_selected(0x8495, 2, !object_test_flag(0x4D, 4));
    choice_set_selected(0x849F, 0, dat_0b491c);
    choice_set_selected(0x84A9, 1, object_is_absent(0x4D) && !object_test_flag(0x4D, 0x40));
    choice_set_selected(0x84A9, 2, object_is_absent(0x4D) && object_test_flag(0x4D, 0x40)
                        && !object_test_flag(0x4D, 0x80));
    choice_set_selected(0x84A9, 3, object_is_absent(0x4D) && object_test_flag(0x4D, 0x40)
                        && !object_test_flag(0x4D, 0x80));
    choice_set_selected(0x84A9, 4, object_is_absent(0x4D) && object_test_flag(0x4D, 0x80));
    choice_set_selected(0x84A9, 5, race_get_class(25) != 0);
    choice_set_selected(0x84A9, 6, object_is_absent(0x5E));
    choice_set_selected(0x84B6, 0, 1);
    choice_set_selected(0x84B6, 1, 1);
    choice_set_selected(0x84B6, 2, 1);
}

void dialog_slot24_run(unsigned short node)
{
    dialog_slot24_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot24_topic() : node);
}

int sub_05f040(void)
{
    if (system_test_flag(0x83, 4))
        return 0x84B9;
    return 0xB97;
}

void sub_05f070(void)
{
    if (race_get_dialog_node(25) == (short)6) {
        dialog_clip_play(0x20D);
    } else {
        dialog_clip_play(0x206);
        dialog_clip_play(0x20D);
        dialog_clip_play(0x207);
    }
    dialog_draw_portrait(dialog_portrait_index(25, race_get_dialog_node(25)));
}

void sub_05f0d0(void)
{
    dat_0b4888 = 1;
    queue_schedule_event(sub_011910, 10);
}

void sub_05f0f0(void)
{
    dat_0b4921 = 1;
}

void sub_05f100(unsigned short list, unsigned short item)
{
    if (item <= (unsigned short)1) {
        choice_set_selected(list, 0, 0);
        choice_set_selected(list, 1, 0);
    }
}

void sub_05f130(void)
{
    colony_adjust_rate_all_race(25, -10);
}

void sub_05f150(void)
{
    colony_adjust_rate_all_race(25, -10);
}

void sub_05f170(void)
{
    dat_0b4922 = 1;
}

void sub_05f180(void)
{
    race_set_class(25, 1);
}

void sub_05f1a0(void)
{
    colony_adjust_rate_all_race(25, -10);
}

void sub_05f1c0(unsigned short list, unsigned short item)
{
    choice_set_selected(list, item, 0);
}

void sub_05f1e0(void)
{
    colony_adjust_rate_all_race(25, 10);
}

void sub_05f200(void)
{
    colony_adjust_rate_all_race(25, 15);
}

void sub_05f220(void)
{
    system_set_flag(0x83, 1, 0);
    system_mark_visited(0x83);
}

void sub_05f240(void)
{
    race_set_met(25);
}

void sub_05f250(void)
{
    dat_0b4891 = 1;
}

void sub_05f260(void)
{
    dat_0b4923 = 1;
}

void sub_05f270(void)
{
    dat_0b4887 = 1;
}
