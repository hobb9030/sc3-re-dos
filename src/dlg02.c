/* Dialog of race slot 2, SC3.EXE 0x585F0-0x58AE0. */
#include "dialog.h"

extern short dat_0b4852;
extern char dat_0b4880, dat_0b488a, dat_0b489c, dat_0b489d, dat_0b489e, dat_0b489f, dat_0b48a0, dat_0b48a1,
            dat_0b48a8, dat_0b48a9, dat_0b48de;
extern int dat_0b48a4;
extern unsigned short dat_0db974[6];            /* nodes without voice */
extern struct voice_map dat_0db980[23];
void sub_012630(void);

unsigned short dialog_slot02_topic(void)
{
    if (!race_test_flag(2, 8)) {
        race_set_flag(2, 8, 1);
        return 0xB8;
    }
    if (!race_get_class(2))
        return 0x147;
    if (dat_0b48a8 && dat_0b4852 == (short)0x156)
        return 0x13C;
    if (object_is_absent(0x41)) {
        if (dat_0b48de) {
            if (choice_is_asked(0x80A6, 0))
                return 0x13B;
            return 0x130;
        }
        if (choice_is_asked(0x11C, 0))
            return 0x128;
        return 0x11C;
    }
    if (dat_0b48a4)
        return 0x12C;
    if (dat_0b489e) {
        if (dat_0b489f)
            return 0x10F;
        return 0x10D;
    }
    if (dat_0b48a1) {
        if (choice_is_asked(0xF6, 0))
            return 0x10B;
        return 0xF6;
    }
    if (!encounter_get_flag()) {
        if (dat_0b48a9)
            return 0xD9;
        if (dat_0b489c)
            return 0xD0;
        return 0xCC;
    }
    return 0xC9;
}

short dialog_slot02_voice(unsigned short node, unsigned short item)
{
    long i;

    for (i = 0; i < 6; i++)
        if (dat_0db974[i] == node)
            return -1;
    for (i = 0; i < 23; i++)
        if (dat_0db980[i].node == node)
            return dat_0db980[i].voice;
    return choice_is_valid(node, item);
}

void dialog_slot02_choices(void)
{
    choice_set_selected(0x804D, 1, dat_0b488a);
    choice_set_selected(0x8053, 2, dat_0b489c);
    choice_set_selected(0x8054, 2, dat_0b4880);
    choice_set_selected(0x8055, 3, dat_0b489c);
    choice_set_selected(0x8056, 0, !choice_is_asked(0x8056, 0) && !dat_0b48a9 && dat_0b489c);
    choice_set_selected(0x8056, 3, dat_0b4880);
    choice_set_selected(0x8076, 2, dat_0b48a1);
    choice_set_selected(0x8076, 3, dat_0b4880);
    choice_set_selected(0x8077, 1, dat_0b48a1);
    choice_set_selected(0x808B, 0, dat_0b489d);
    choice_set_selected(0x808B, 1, !choice_is_asked(0x808B, 1) && !dat_0b489d);
    choice_set_selected(0x808B, 3, dat_0b4880);
    choice_set_selected(0x808C, 1, dat_0b489d);
    choice_set_selected(0x808C, 3, dat_0b4880);
    choice_set_selected(0x809D, 0, object_is_absent(0x41));
    choice_set_selected(0x80A5, 2, object_is_absent(0x41));
    choice_set_selected(0x80B8, 0, object_is_absent(0x5E) && !race_is_met(2));
    choice_set_selected(0x8069, 1, dat_0b489d);
}

void dialog_slot02_run(unsigned short node)
{
    dialog_slot02_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot02_topic() : node);
}

void sub_0589e0(void)
{
    dat_0b48a0 = 1;
}

void sub_0589f0(void)
{
    dat_0b48a9 = 1;
}

int sub_058a00(void)
{
    return (dat_0b489f != 0) + 0x11D;
}

void sub_058a20(void)
{
}

void sub_058a30(void)
{
    dat_0b489e = 1;
}

void sub_058a40(void)
{
    dat_0b489f = 1;
}

void sub_058a50(void)
{
    planet_mark_explored(0x159);
    planet_mark_explored(0x156);
}

void sub_058a70(void)
{
    object_mark_used(0x41);
    digsite_special_reset();
    dat_0b48a4++;
}

void sub_058a90(void)
{
    sub_012630();
    dat_0b48a8 = 1;
    dialog_end();
}

void sub_058ab0(void)
{
    race_set_class(2, 0);
    object_mark_used(0x41);
}

void sub_058ad0(void)
{
    race_set_met(2);
}
