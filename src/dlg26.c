/* Dialog of race slot 26 (race 27), SC3.EXE 0x5F7F0-0x5FDA0. */
#include "dialog.h"

extern short dat_0b4852;
extern char dat_0b4881, dat_0b4885, dat_0b488b, dat_0b488d, dat_0b4891, dat_0b4898, dat_0b48e6, dat_0b492a,
            dat_0b492b, dat_0b4938, dat_0b4939, dat_0b4940;
extern unsigned dat_0b493c, dat_0b4944;
extern unsigned short dat_0dbbf8[4], dat_0dbc00[2];

unsigned short dialog_slot26_topic(void)
{
    if (!race_test_flag(27, 8)) {
        race_set_flag(27, 8, 1);
        return 0xC21;
    }
    if (dat_0b4938)
        return 0xC2F;
    if (!race_get_class(27)) {
        if (!dat_0b492b)
            return 0xC2A;
        return 0xC2E;
    }
    if (race_test_flag(27, 0x10))
        return 0xC2C;
    if (dat_0b4898)
        return 0xC28;
    if (!race_test_flag(27, 4)) {
        if (dat_0b493c >= 4)
            dat_0b493c = 0;
        return dat_0dbbf8[dat_0b493c++];
    }
    if (dat_0b4944 >= 2)
        dat_0b4944 = 0;
    return dat_0dbc00[dat_0b4944++];
}

void dialog_slot26_choices(void)
{
    choice_set_selected(0x850F, 0, 1);
    choice_set_selected(0x850F, 1, dat_0b488d);
    choice_set_selected(0x850F, 2, dat_0b4891);
    choice_set_selected(0x850F, 3, 1);
    choice_set_selected(0x850F, 4, 1);
    choice_set_selected(0x850F, 5, dat_0b4885 && dat_0b4852 == (short)0xD3);
    choice_set_selected(0x8518, 2, dat_0b4885 && dat_0b4852 == (short)0xD3);
    choice_set_selected(0x852E, 0, 1);
    choice_set_selected(0x852E, 1, dat_0b488d);
    choice_set_selected(0x852E, 2, dat_0b4891);
    choice_set_selected(0x852E, 3, 1);
    choice_set_selected(0x852E, 4, 0);
    choice_set_selected(0x852E, 5, 1);
    choice_set_selected(0x852E, 6, 1);
    choice_set_selected(0x852E, 7, object_is_absent(0x4F));
    choice_set_selected(0x852E, 8, 0);
    choice_set_selected(0x852E, 9, 0);
    choice_set_selected(0x852E, 10, 0);
    choice_set_selected(0x852E, 11, dat_0b48e6);
    choice_set_selected(0x852E, 12, object_is_absent(0x4E));
    choice_set_selected(0x852E, 13, dat_0b492a);
    choice_set_selected(0x852E, 14, object_is_absent(0x50));
    choice_set_selected(0x8532, 2, dat_0b4940);
    choice_set_selected(0x8532, 3, dat_0b4940);
    choice_set_selected(0x8519, 1, dat_0b488b);
}

void dialog_slot26_run(unsigned short node)
{
    dialog_slot26_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot26_topic() : node);
}

void sub_05fb80(void)
{
}

void sub_05fb90(unsigned short list, unsigned short item)
{
    if (item != (unsigned short)6)
        choice_set_selected(list, item, 0);
}

void sub_05fbb0(void)
{
    dat_0b4939 = 1;
    dat_0b4881 = 1;
}

void sub_05fbc0(void)
{
    dat_0b4881 = 1;
}

void sub_05fbd0(void)
{
    dat_0b4938 = 1;
}

void sub_05fbe0(void)
{
    race_set_class(27, 0);
    race_set_flag(27, 0x10, 1);
}

void sub_05fc40(unsigned short list, unsigned short item)
{
    switch (item) {
    case 2:
        choice_set_selected(list, item, 0);
        choice_set_selected(list, 3, 1);
        break;
    case 3:
        choice_set_selected(list, item, 0);
        choice_set_selected(list, 4, 1);
        break;
    case 7:
        choice_set_selected(list, item, 0);
        choice_set_selected(list, 8, 1);
        break;
    case 8:
        choice_set_selected(list, item, 0);
        choice_set_selected(list, 9, 1);
        break;
    case 9:
        choice_set_selected(list, item, 0);
        choice_set_selected(list, 10, 1);
        break;
    default:
        choice_set_selected(list, item, 0);
        break;
    case 15:
        break;
    }
}

void sub_05fd40(void)
{
    dat_0b4940 = 1;
}

void sub_05fd50(void)
{
    race_set_class(27, 1);
}

void sub_05fd70(unsigned short list, unsigned short item)
{
    if (item != (unsigned short)3)
        choice_set_selected(list, item, 0);
}

void sub_05fd90(void)
{
    planet_mark_explored(0x214);
}
