/* Dialog of race slot 25 (race 26), SC3.EXE 0x5F280-0x5F7F0.
 * The module starts with the initialiser of the local array of sub_05f5a0 (wcc386 keeps it in
 * the code segment, in front of the first function). */
#include "dialog.h"

extern short dat_0b4852, dat_0b4856;
extern char dat_0b4880, dat_0b4888, dat_0b488d, dat_0b48c0, dat_0b48e8, dat_0b4921, dat_0b4926, dat_0b4927,
            dat_0b4928, dat_0b4929, dat_0b492b;
extern int dat_0b4934;
extern unsigned dat_0b492c;
extern unsigned short dat_0dbbf0[4];
void sub_0118f0(void);
void sub_0121d0(void);
unsigned short sub_05f5a0(void);
unsigned short sub_05f760(void);

unsigned short dialog_slot25_topic(void)
{
    unsigned short node = 0xFFFF;

    if (encounter_is_none()) {
        if (race_get_class(26)) {
            node = 0xBE9;
        } else if (dat_0b492b) {
            if (dat_0b4929)
                node = 0xBF0;
            else
                node = 0xBFD;
        } else if (!race_test_flag(26, 8)) {
            race_set_flag(26, 8, 1);
            node = 0xBA0;
            planet_mark_explored(0x324);
        } else if (dat_0b4927 && dat_0b48c0) {
            node = 0xBAF;
        } else if (dat_0b4928 && !race_get_class(8)) {
            node = 0xBB1;
        } else if (dat_0b4926 && !race_get_class(2)) {
            node = 0xBB7;
        } else {
            node = sub_05f5a0();
        }
    } else if (dat_0b4852 == (short)0x166) {
        node = 0xC02;
        planet_mark_explored(0x166);
    } else if (dat_0b492b) {
        node = 0xC1E;
    } else if (race_get_class(26) == (char)2) {
        node = sub_05f760();
    }
    return node;
}

void dialog_slot25_choices(void)
{
    choice_set_selected(0x84CB, 4, dat_0b488d);
    choice_set_selected(0x84CB, 5, dat_0b48e8 && !race_test_flag(26, 4));
    choice_set_selected(0x84CB, 6, dat_0b4934 && !choice_is_asked(0x84CB, 6));
    choice_set_selected(0x84CB, 7, dat_0b4921);
    choice_set_selected(0x84CB, 8, dat_0b4888 && !object_test_flag(0x4D, 4) && !choice_is_asked(0x84CB, 8));
    choice_set_selected(0x84CB, 9, object_test_flag(0x4D, 4) && !choice_is_asked(0x84CB, 9));
    choice_set_selected(0x84CB, 10, object_is_absent(0x3A));
    choice_set_selected(0x84EE, 0, object_is_absent(0x5E));
    choice_set_selected(0x84FE, 0, 1);
    choice_set_selected(0x84FE, 1, dat_0b4880);
}

void dialog_slot25_run(unsigned short node)
{
    dialog_slot25_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot25_topic() : node);
}

unsigned short sub_05f5a0(void)
{
    unsigned short nodes[3] = { 0xBA8, 0xBA9, 0xBAE };

    return nodes[sub_06171c() % 3];
}

void sub_05f5d0(unsigned short list, unsigned short item)
{
    if (item == (unsigned short)2)
        dat_0b4856 = 1;
}

void sub_05f5e0(unsigned short list, unsigned short item)
{
    if (item == (unsigned short)1)
        dat_0b4856 = item;
}

void sub_05f5f0(unsigned short list, unsigned short item)
{
    if (item == (unsigned short)1)
        dat_0b4856 = item;
}

int sub_05f600(void)
{
    if (!race_get_class(8) && !race_get_class(2))
        return 0xBB9;
    return 0xBA7;
}

void sub_05f630(void)
{
    race_set_class(26, 2);
}

void sub_05f650(void)
{
    dat_0b4926 = 0;
}

void sub_05f660(void)
{
    dat_0b4928 = 0;
}

void sub_05f670(void)
{
    dat_0b4927 = 0;
}

void sub_05f6b0(unsigned short list, unsigned short item)
{
    switch (item) {
    case 1:
    case 2:
    case 3:
    case 8:
    case 9:
    case 10:
        choice_set_selected(list, item, 0);
    }
}

void sub_05f6e0(unsigned short list, unsigned short item)
{
    if (item == (unsigned short)1)
        choice_set_selected(0x84CB, 11, 1);
}

void sub_05f700(void)
{
    race_set_class(26, 2);
    queue_cancel_event(sub_0121d0);
}

void sub_05f720(void)
{
    object_consume(0x59);
    dat_0b4929 = 0;
}

void sub_05f740(void)
{
    race_set_met(26);
}

unsigned short sub_05f760(void)
{
    unsigned n = ++dat_0b492c;

    switch (n - 1) {
    case 0:
        return 0xC15;
    case 1:
        return 0xC17;
    case 2:
        return 0xC1A;
    case 3:
        return 0xC1C;
    }
    return dat_0dbbf0[sub_06171c() % 4];
}

void sub_05f7c0(unsigned short list, unsigned short item)
{
    if (item != (unsigned short)2)
        choice_set_selected(list, item, 0);
}

void sub_05f7e0(void)
{
    queue_schedule_event(sub_0118f0, 0);
}
