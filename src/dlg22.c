/* Dialog of race slot 22, SC3.EXE 0x5E040-0x5E610. */
#include "dialog.h"

extern short dat_0b4852;
extern char dat_0b4891, dat_0b489c, dat_0b488d, dat_0b48a0, dat_0b48b0, dat_0b48c2, dat_0b48d1, dat_0b4903,
            dat_0b490b, dat_0b490c, dat_0b490d, dat_0b490e, dat_0b490f, dat_0b4910, dat_0b4911, dat_0b4912;
extern int dat_0b4914;
extern unsigned dat_0b4918;
extern unsigned short dat_0dbbe8[3];
char sub_011ff0(void);
void sub_0116b0(void);
void sub_0116d0(void);
void sub_012920(void);

unsigned short dialog_slot22_topic(void)
{
    unsigned short node = 0xFFFF;

    if (dat_0b4911 || dat_0b4910) {
        dat_0b4910 = 0;
        node = 0xA33;
    } else if (!planet_test_flag(0x1AA, 0x2000)) {
        planet_mark_explored(0x1AA);
        if (dat_0b4852 != (short)0x1AA) {
            node = 0x9B0;
        } else {
            planet_set_flag(0x1AA, 0x2000, 1);
            node = 0x9B1;
        }
    } else if (encounter_is_none()) {
        if (race_get_class(22) == (char)2 && colony_get_race(dat_0b4852) == (char)0x16) {
            if (dat_0b490d) {
                dat_0b490d = 0;
                node = 0x9FA;
            } else if (sub_011ff0()) {
                node = 0xA0B;
            }
        } else if (race_test_flag(22, 2) && !choice_is_asked(0xA0B, 0)) {
            queue_cancel_event(sub_0116b0);
            race_set_flag(22, 2, 0);
            dat_0b490e = 1;
            node = 0x9F6;
        } else {
            node = 0x9C4;
        }
    } else if (race_get_class(22) && sub_011ff0()) {
        if (!dat_0b4912) {
            dat_0b4912 = 1;
            node = 0xA2D;
        } else {
            node = 0xA2F;
        }
    }
    return node;
}

void dialog_slot22_choices(void)
{
    choice_set_selected(0x8428, 0, 1);
    choice_set_selected(0x8428, 1, 1);
    choice_set_selected(0x8428, 2, 1);
    choice_set_selected(0x8428, 3, 1);
    choice_set_selected(0x8428, 4, 1);
    choice_set_selected(0x8428, 5, dat_0b488d);
    choice_set_selected(0x8428, 6, object_is_absent(0x5E) && !race_get_class(22));
    choice_set_selected(0x843F, 3, dat_0b490c);
    choice_set_selected(0x8440, 1, dat_0b4903 || choice_is_asked(0x8D5, 0));
    choice_set_selected(0x8440, 2, dat_0b48d1);
    choice_set_selected(0x8440, 3, dat_0b48a0);
}

void dialog_slot22_run(unsigned short node)
{
    dialog_slot22_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot22_topic() : node);
}

void sub_05e320(void)
{
    if (race_get_dialog_node(22) == (short)3)
        dialog_clip_play(0x1D0);
    else
        dialog_clip_play(0x1CE);
    dialog_draw_portrait(dialog_portrait_index(22, race_get_dialog_node(22)));
}

void sub_05e370(void)
{
    if (race_get_dialog_node(22) == (short)3)
        dialog_clip_play(0x1D2);
    else
        dialog_clip_play(0x1CF);
    dialog_draw_portrait(dialog_portrait_index(22, race_get_dialog_node(22)));
}

void sub_05e3c0(void)
{
    queue_schedule_event(sub_0116d0, 10);
}

void sub_05e3e0(unsigned short list, unsigned short item)
{
    if (item <= (unsigned short)4)
        choice_set_selected(list, item, 0);
}

void sub_05e400(void)
{
    int i;

    for (i = 0; i < 29; i++)
        if (!race_get_class((signed char)i) && i != 17)
            colony_adjust_rate_all_race((signed char)i, -10);
}

unsigned short sub_05e440(void)
{
    if (dat_0b4918 <= 2)
        return dat_0dbbe8[dat_0b4918++];
    return dat_0dbbe8[sub_06171c() % 3];
}

void sub_05e480(void)
{
    dat_0b490c = 1;
}

void sub_05e490(void)
{
    dat_0b4914++;
}

int sub_05e4a0(void)
{
    return dat_0b4914 > 20 ? 0xA36 : 0xA35;
}

void sub_05e4c0(void)
{
    dat_0b4911 = 1;
}

void sub_05e4d0(void)
{
    dat_0b4911 = 0;
    race_set_class(22, 0);
    queue_schedule_event(sub_012920, 0);
}

void sub_05e500(void)
{
    dat_0b48b0 = 1;
}

void sub_05e510(void)
{
    race_set_met(22);
}

void sub_05e520(void)
{
    dat_0b4891 = 1;
}

void sub_05e530(void)
{
    dat_0b490f = 1;
}

int sub_05e540(void)
{
    if (!choice_is_asked(0xA17, 0))
        return 0xA17;
    if ((dat_0b4903 || choice_is_asked(0x8D5, 0)) && !object_test_flag(0x61, 4) && choice_is_asked(0x8440, 1))
        return 0xA18;
    if (!choice_is_asked(0xA19, 0))
        return 0xA19;
    if (!dat_0b490b) {
        dat_0b490b = 1;
        return 0xA20;
    }
    return 0xA26;
}

void sub_05e5e0(void)
{
    object_consume(0x61);
}

void sub_05e5f0(void)
{
    dat_0b48c2 = 1;
}

void sub_05e600(void)
{
    dat_0b489c = 1;
}
