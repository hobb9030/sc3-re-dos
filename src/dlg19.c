/* Dialog of race slot 19 (race 18), SC3.EXE 0x5D490-0x5D930. */
#include "dialog.h"

extern short dat_0b4852, dat_0b4856;
extern char dat_0b4881, dat_0b4891, dat_0b48f6, dat_0b48f7, dat_0b48f8, dat_0b48f9, dat_0b48fa, dat_0b48fb,
            dat_0b490f;
char sub_011fb0(void);
char quest_any_planet_marked(void);
void orbit_planet_mark(void);

unsigned short dialog_slot19_topic(void)
{
    unsigned short node = 0xFFFF;

    if (planet_test_flag(dat_0b4852, 0x200)) {
        node = 0x7F9;
    } else if (dat_0b4852 == (short)0x283) {
        if (!dat_0b48f9) {
            node = 0x814;
        } else if (encounter_is_active()) {
            node = 0x816;
        } else if (!race_test_flag(18, 8)) {
            race_set_flag(18, 8, 1);
            node = 0x817;
        } else {
            node = 0x87A;
        }
    } else if (encounter_is_active()) {
        node = 0x87B;
    }
    return node;
}

void dialog_slot19_choices(void)
{
    choice_set_selected(0x836D, 0, dat_0b48fa);
    choice_set_selected(0x836D, 1, dat_0b48f7);
    choice_set_selected(0x8391, 0, object_is_absent(0x5E) && !race_is_met(18));
    choice_set_selected(0x8391, 1, dat_0b490f);
    choice_set_selected(0x8391, 2, !choice_is_asked(0x8391, 2) && dat_0b48f7);
    choice_set_selected(0x8391, 3, dat_0b48f6);
    choice_set_selected(0x8391, 4, 0);
    choice_set_selected(0x8391, 5, !choice_is_asked(0x8391, 5) && dat_0b48f8);
    choice_set_selected(0x8391, 6, !choice_is_asked(0x8391, 6) && dat_0b48f8);
    choice_set_selected(0x8391, 7, 0);
    choice_set_selected(0x8392, 0, 1);
    choice_set_selected(0x8392, 1, 1);
    choice_set_selected(0x8392, 2, 1);
    choice_set_selected(0x8392, 3, 1);
    choice_set_selected(0x8392, 4, 1);
    choice_set_selected(0x8392, 5, 1);
    choice_set_selected(0x8381, 0, sub_011fb0());
}

void dialog_slot19_run(unsigned short node)
{
    dialog_slot19_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot19_topic() : node);
}

void sub_05d750(void)
{
    orbit_planet_mark();
}

void sub_05d760(void)
{
    dat_0b48f6 = 1;
    dat_0b48fb = 1;
}

void sub_05d770(unsigned short list, unsigned short item)
{
    if (item <= (unsigned short)1)
        dat_0b48f7 = 1;
}

void sub_05d780(void)
{
    dat_0b4891 = 1;
}

void sub_05d790(unsigned short list, unsigned short item)
{
    if (item == 0)
        dat_0b48f9 = 1;
}

void sub_05d7a0(void)
{
    dat_0b4856 = 0xE;
    dialog_end_game_over();
}

void sub_05d7b0(void)
{
    dat_0b4856 = 0xF;
    dialog_end_game_over();
}

void sub_05d7c0(void)
{
    dat_0b4856 = 0x10;
    dialog_end_game_over();
}

void sub_05d7d0(void)
{
    dat_0b4856 = 0x11;
    dialog_end_game_over();
}

void sub_05d7e0(void)
{
    dat_0b48fa = 1;
    object_consume(0x44);
}

void sub_05d800(void)
{
    object_consume(0x45);
}

void sub_05d810(unsigned short list, unsigned short item)
{
    switch (item) {
    case 3:
        choice_set_selected(list, 4, 1);
        choice_set_selected(list, 7, 1);
        choice_set_selected(list, item, 0);
        break;
    default:
        choice_set_selected(list, 7, 1);
        choice_set_selected(list, item, 0);
        break;
    case 7:
    case 8:
        break;
    }
}

void sub_05d870(unsigned short list, unsigned short item)
{
    if (item != (unsigned short)6)
        choice_set_selected(list, item, 0);
}

int sub_05d890(void)
{
    if (choice_is_asked(0x8391, 2))
        return 0x83E;
    return 0x8393;
}

int sub_05d8c0(void)
{
    if (!quest_any_planet_marked() || dat_0b48fa)
        return 0x84A;
    return 0x852;
}

void sub_05d8e0(void)
{
    dat_0b48f8 = 1;
}

void sub_05d8f0(void)
{
    race_set_met(18);
}

void sub_05d900(void)
{
    dat_0b48fa = 1;
}

void sub_05d910(void)
{
}

void sub_05d920(void)
{
    dat_0b4881 = 1;
}
