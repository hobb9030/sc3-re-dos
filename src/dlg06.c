/* Dialog of race slot 6 (race 5), SC3.EXE 0x58FB0-0x59570. */
#include "dialog.h"

extern short dat_0b4852;
extern char dat_0b4880, dat_0b488b, dat_0b48c0, dat_0b48c1, dat_0b48c2, dat_0b48c3;
extern int dat_0b48bc;
extern unsigned dat_0b48b8;
extern unsigned short dat_0dba30[6];
extern struct voice_map dat_0dba3c[3];
char colonies_side5_all_flagged(void);
void colony_join_side5(int colony);
void sub_010fa0(void);

unsigned short dialog_slot06_topic(void)
{
    unsigned short node = 0xFFFF;

    if (!race_test_flag(5, 8)) {
        race_set_flag(5, 8, 1);
        node = 0x272;
    } else if (!dat_0b4880) {
        if (dat_0b48bc == 0 || (dat_0b48bc != 0 && dat_0b48c1))
            node = 0x2A3;
        else if (dat_0b48b8 < 6)
            node = dat_0dba30[dat_0b48b8++];
        else if (!choice_is_asked(0x2A9, 0))
            node = 0x2A9;
        else
            node = 0x2B0;
    } else if (encounter_is_none() && dat_0b48c2) {
        if (!colony_test_flag(dat_0b4852, 1)) {
            if (!choice_is_asked(0x2C9, 0))
                node = 0x2C9;
            else
                node = 0x2EC;
        } else if (!colony_get_side(dat_0b4852)) {
            if (!colony_test_flag(dat_0b4852, 2)) {
                colony_set_flag(dat_0b4852, 2, 1);
                node = 0x2F0;
            } else {
                node = 0x301;
            }
        }
    } else if (!fleet_get_side(encounter_get_fleet())) {
        node = 0x2C9;
    } else {
        node = 0x2B0;
    }
    return node;
}

void dialog_slot06_choices(void)
{
    choice_set_selected(0x811A, 1, dat_0b488b);
    choice_set_selected(0x8153, 2, dat_0b48c2);
    choice_set_selected(0x816E, 0, colony_get_race(dat_0b4852) == (char)5 && race_get_class(5) == (char)2);
    choice_set_selected(0x8171, 1, can_afford(dat_0b4852));
    choice_set_selected(0x8173, 4, colonies_side5_all_flagged());
    choice_set_selected(0x817E, 0, !colony_get_side(dat_0b4852) && object_is_absent(0x5E) && !race_is_met(5));
    choice_set_selected(0x817F, 8, !colony_get_side(dat_0b4852));
    choice_set_selected(0x817F, 9, colony_get_side(dat_0b4852) != 0);
    choice_set_selected(0x8180, 6, !colony_get_side(dat_0b4852));
    choice_set_selected(0x8180, 7, colony_get_side(dat_0b4852) != 0);
    choice_set_selected(0x8143, 3, !dat_0b4880);
}

short dialog_slot06_voice(unsigned short node, unsigned short item)
{
    long i;

    for (i = 0; i < 3; i++)
        if (dat_0dba3c[i].node == node)
            return choice_is_valid(dat_0dba3c[i].voice, 0);
    return choice_is_valid(node, item);
}

void dialog_slot06_run(unsigned short node)
{
    dialog_slot06_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot06_topic() : node);
}

void sub_059320(unsigned short list, unsigned short item)
{
    if (item == (unsigned short)1)
        choice_set_selected(list, item, 0);
}

void sub_059340(void)
{
    dat_0b488b = 1;
}

void sub_059350(unsigned short list, unsigned short item)
{
    switch (item) {
    case 0:
    case 2:
    case 4:
        choice_set_selected(list, item, 0);
    }
    choice_set_selected(list, 5, 0);
}

int sub_059390(void)
{
    if (dat_0b48c1)
        return 0x814D;
    return 0x8139;
}

void sub_0593b0(void)
{
    dat_0b48c1 = 1;
}

void sub_0593c0(unsigned short list, unsigned short item)
{
    switch (item) {
    case 1:
        choice_set_selected(list, 2, 1);
        choice_set_selected(list, item, 0);
        break;
    case 2:
        choice_set_selected(list, item, 0);
        break;
    }
}

void sub_059410(unsigned short list, unsigned short item)
{
    if (item == (unsigned short)2)
        choice_set_selected(list, item, 0);
}

void sub_059430(void)
{
    ru_spend(5);
}

void sub_059440(void)
{
    if (++dat_0b48bc > 3)
        queue_schedule_event(event_icom_gameover, 1);
    dialog_end_and_fight();
}

void sub_059470(void)
{
    queue_schedule_event(sub_010fa0, 0);
}

int sub_059480(void)
{
    if (!dat_0b48c0) {
        dat_0b48c0 = 1;
        return 0x2F1;
    }
    return 0x2F6;
}

void sub_0594a0(void)
{
    object_consume(0x53);
}

void sub_0594b0(void)
{
    dat_0b48c3 = 1;
}

int sub_0594c0(void)
{
    if (dat_0b48c3)
        return 0x314;
    return 0x316;
}

void sub_0594e0(unsigned short list, unsigned short item)
{
    if (item == 0) {
        choice_set_selected(list, item, 0);
        choice_set_selected(list, 1, 1);
    }
}

void sub_059510(void)
{
    planet_mark_explored(0x86);
}

int sub_059520(void)
{
    return cost_get(dat_0b4852);
}

void sub_059530(void)
{
    colony_join_side5(dat_0b4852);
    if (colonies_side5_all_flagged())
        race_set_class(5, 0);
}

void sub_059560(void)
{
    race_set_met(5);
}
