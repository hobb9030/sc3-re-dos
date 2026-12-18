/* Dialog of race slot 18 (race 17), SC3.EXE 0x5CF30-0x5D490. */
#include "dialog.h"

extern short dat_0b4850, dat_0b4852, dat_0b4856;
extern char dat_0b488c, dat_0b488d, dat_0b4891, dat_0b4892, dat_0b48f1, dat_0b48f2, dat_0b48f3, dat_0b48f4,
            dat_0b48f5;
void sub_010e50(void);
void sub_012a30(void);

unsigned short dialog_slot18_topic(void)
{
    unsigned short node = 0xFFFF;

    if (!race_test_flag(17, 8)) {
        planet_mark_explored(0x2A6);
        race_set_flag(17, 8, 1);
        node = 0x77A;
    } else if (dat_0b4850 == (short)0x75) {
        if (system_test_flag(0x75, 0x200)) {
            node = 0x7B9;
        } else {
            system_set_flag(0x75, 0x200, 1);
            node = 0x7B8;
        }
    } else if (dat_0b4852 == (short)0x2A6) {
        node = 0x790;
    }
    return node;
}

void dialog_slot18_choices(void)
{
    choice_set_selected(0x8366, 5, dat_0b488d);
    choice_set_selected(0x8366, 3, dat_0b4891);
    choice_set_selected(0x8363, 3, choice_is_asked(0x49E, 0));
    choice_set_selected(0x8365, 9, dat_0b48f3);
    choice_set_selected(0x8365, 10, dat_0b48f5);
    choice_set_selected(0x8365, 3, dat_0b48f1 && object_is_absent(0x43));
    choice_set_selected(0x8365, 4, dat_0b48f2 && object_is_absent(0x43));
    choice_set_selected(0x8365, 5, dat_0b4850 == (short)0x80 && race_test_flag(15, 1));
    choice_set_selected(0x8365, 6, object_test_flag(0x2A, 4));
    choice_set_selected(0x8365, 7, object_test_flag(0x64, 4));
    choice_set_selected(0x836A, 6, object_is_absent(0x43));
    choice_set_selected(0x836B, 4, dat_0b488c);
}

void dialog_slot18_run(unsigned short node)
{
    dialog_slot18_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot18_topic() : node);
}

void sub_05d190(unsigned short list, unsigned short item)
{
    switch (item) {
    case 1:
        choice_set_selected(list, 2, 1);
        choice_set_selected(list, 5, 1);
        break;
    case 2:
        choice_set_selected(list, 3, 1);
        break;
    case 3:
        choice_set_selected(list, 6, 1);
        break;
    }
}

void sub_05d1f0(unsigned short list, unsigned short item)
{
    if (item == 0) {
        choice_set_selected(list, 1, 1);
        choice_set_selected(list, 2, 1);
        choice_set_selected(list, 4, 1);
    }
}

void sub_05d230(unsigned short list, unsigned short item)
{
    if (item == (unsigned short)1)
        choice_set_selected(0x8367, 2, 1);
}

void sub_05d250(void)
{
    sub_010e50();
}

int sub_05d260(void)
{
    if (dat_0b4892)
        return 0x7EC;
    return 0x7EE;
}

int sub_05d280(void)
{
    if (!planet_test_flag(0x2A6, 0x2000)) {
        planet_set_flag(0x2A6, 0x2000, 1);
        return 0x8364;
    }
    return 0x8365;
}

void sub_05d2c0(void)
{
    dat_0b48f4 = 1;
}

void sub_05d2d0(unsigned short list, unsigned short item)
{
    switch (item) {
    case 7:
        choice_set_selected(list, item, 0);
        choice_set_selected(list, 8, 1);
        break;
    case 8:
        choice_set_selected(list, item, 0);
        break;
    case 10:
        dat_0b48f5 = 0;
        break;
    }
}

void sub_05d340(void)
{
    dat_0b48f3 = 1;
}

void sub_05d350(unsigned short list, unsigned short item)
{
    switch (item) {
    case 2:
        choice_set_selected(list, item, 0);
        choice_set_selected(list, 3, 1);
        break;
    case 3:
        choice_set_selected(list, item, 0);
        break;
    }
}

void sub_05d3a0(unsigned short list, unsigned short item)
{
    switch (item) {
    case 3:
        choice_set_selected(list, item, 0);
        choice_set_selected(list, 4, 1);
        break;
    case 4:
        choice_set_selected(list, item, 0);
        choice_set_selected(list, 5, 1);
        break;
    case 5:
        choice_set_selected(list, item, 0);
        break;
    }
}

void sub_05d420(void)
{
    object_mark_used(0x43);
    dat_0b48f1 = 1;
    dat_0b48f2 = 0;
}

void sub_05d440(void)
{
    dat_0b48f2 = 1;
}

void sub_05d450(void)
{
    object_mark_used(0x43);
    dat_0b48f1 = 1;
}

void sub_05d470(void)
{
    dat_0b4856 = 0x13;
}

void sub_05d480(void)
{
    queue_schedule_event(sub_012a30, 0);
}
