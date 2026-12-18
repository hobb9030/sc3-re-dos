/* Dialog of race slot 13, SC3.EXE 0x5BE00-0x5C3E0. */
#include "dialog.h"

extern short dat_0b4850;
extern char dat_0b4880, dat_0b488a, dat_0b488b, dat_0b488d, dat_0b489c, dat_0b489d, dat_0b48ad, dat_0b48b0,
            dat_0b48dc, dat_0b48dd, dat_0b4909;
extern unsigned dat_0b48d8;
void sub_010ff0(void);
void sub_0127a0(void);

unsigned short dialog_slot13_topic(void)
{
    unsigned short node = 0xFFFF;

    if (!race_test_flag(13, 8)) {
        race_set_flag(13, 8, 1);
        node = 0x56F;
    } else if (dat_0b4880) {
        node = !race_get_class(13) ? 0xFFFF : 0x5E8;
    } else if (!choice_is_asked(0x5E3, 0) && system_get(0x2D) == 0) {
        node = 0x5E3;
    } else {
        switch (dat_0b48d8) {
        case 1:
            node = 0x587;
            break;
        case 2:
            node = 0x588;
            break;
        case 3:
            node = 0x58B;
            break;
        }
    }
    return node;
}

void dialog_slot13_choices(void)
{
    choice_set_selected(0x8279, 3, !choice_is_asked(0x8279, 3) && choice_is_asked(0x572, 0));
    choice_set_selected(0x8279, 4, !choice_is_asked(0x8279, 4) && choice_is_asked(0x573, 0));
    choice_set_selected(0x829C, 1, dat_0b4880);
    choice_set_selected(0x827A, 2, !choice_is_asked(0x827A, 2));
    choice_set_selected(0x828E, 4, dat_0b488d);
    choice_set_selected(0x828F, 0, 1);
    choice_set_selected(0x828F, 1, 1);
    choice_set_selected(0x828F, 2, 1);
    choice_set_selected(0x828F, 3, 1);
    choice_set_selected(0x828F, 4, 1);
    choice_set_selected(0x82C4, 1, dat_0b48dc);
    choice_set_selected(0x82C4, 2, !choice_is_asked(0x82C4, 2) && dat_0b48b0);
    choice_set_selected(0x82C4, 3, !choice_is_asked(0x82C4, 3) && dat_0b489c);
    choice_set_selected(0x82C4, 4, dat_0b4909);
}

void dialog_slot13_run(unsigned short node)
{
    dialog_slot13_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot13_topic() : node);
}

void sub_05c0d0(void)
{
    dat_0b488a = 1;
    dat_0b488b = 1;
}

void sub_05c0e0(void)
{
    dat_0b48d8 = 2;
    dialog_end_and_fight();
}

void sub_05c0f0(void)
{
    dat_0b48d8 = 3;
    dialog_end_and_fight();
}

void sub_05c100(void)
{
    dat_0b48d8 = 1;
}

void sub_05c110(unsigned short list, unsigned short item)
{
    switch (item) {
    case 2:
    case 4:
        break;
    default:
        choice_set_selected(list, item, 0);
    }
}

void sub_05c140(unsigned short list, unsigned short item)
{
    if (item == (unsigned short)2)
        choice_set_selected(list, item, 0);
}

int sub_05c160(void)
{
    switch (dat_0b48d8) {
    case 1:
        return 0x587;
    case 2:
        return 0x588;
    case 3:
        return 0x58E;
    }
    return 0xFFFF;
}

void sub_05c190(unsigned short list, unsigned short item)
{
    switch (item) {
    case 0:
        choice_set_selected(list, 1, 1);
    case 1:
        choice_set_selected(list, 2, 1);
    case 2:
        choice_set_selected(list, item, 0);
    }
}

void sub_05c1f0(unsigned short list, unsigned short item)
{
    if (item != (unsigned short)5)
        choice_set_selected(list, item, 0);
}

void sub_05c210(void)
{
}

void sub_05c220(unsigned short list, unsigned short item)
{
    if (item == (unsigned short)3) {
        choice_set_selected(list, item, 0);
        choice_set_selected(list, 4, 1);
    }
}

void sub_05c250(unsigned short list, unsigned short item)
{
    switch (item) {
    case 0:
        choice_set_selected(list, 1, 1);
    case 1:
        choice_set_selected(list, 2, 1);
        choice_set_selected(list, item, 0);
    }
}

void sub_05c2a0(void)
{
    queue_schedule_event(sub_010ff0, 0);
    dialog_end();
}

int sub_05c2c0(void)
{
    if (dat_0b4850 == (short)0x2E || dat_0b4850 == (short)0x83)
        return 0x5E9;
    return 0x5EA;
}

void sub_05c2f0(void)
{
    dat_0b48dc = 1;
}

void sub_05c300(void)
{
    dat_0b48b0 = 1;
}

void sub_05c310(void)
{
    dat_0b489d = 1;
}

void sub_05c320(unsigned short list, unsigned short item)
{
    switch (item) {
    case 3:
        choice_set_selected(list, 5, 1);
    default:
        choice_set_selected(list, item, 0);
        break;
    case 5:
        break;
    }
}

void sub_05c360(void)
{
    fleet_set_flag(encounter_get_fleet(), 0x200, 0);
}

void sub_05c380(void)
{
    race_set_class(13, 0);
}

void sub_05c390(void)
{
    dat_0b48ad = 1;
    sub_0127a0();
}

void sub_05c3a0(void)
{
    system_set_flag(0x7F, 1, 0);
    system_mark_visited(0x7F);
    planet_mark_explored(0x3D8);
}

void sub_05c3d0(void)
{
    dat_0b48dd = 1;
}
