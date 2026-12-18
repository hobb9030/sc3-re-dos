/* Dialog of race slot 8, SC3.EXE 0x599F0-0x5A060. */
#include "dialog.h"

extern short dat_0b4852;
extern char dat_0b4881, dat_0b488d, dat_0b48b0, dat_0b48cf, dat_0b48d0, dat_0b48d1, dat_0b48d2, dat_0b48f6,
            dat_0b494b;
extern char dat_0aaf88[], dat_0aafc0[];
char sub_011fb0(void);
void sub_011f20(void);
void sub_012360(void);

unsigned short dialog_slot08_topic(void)
{
    if (!race_test_flag(8, 8)) {
        race_set_flag(8, 8, 1);
        return 0x3A1;
    }
    if (!dat_0b48d1)
        return 0x3A1;
    if (encounter_is_none()) {
        if (race_get_class(8) == (char)2 && object_is_absent(0x56) && !choice_is_asked(0x3DB, 0))
            return 0x3DB;
        if (sub_011fb0()) {
            if (!choice_is_asked(0x3EE, 0))
                return 0x3EE;
            if (race_get_class(8) == (char)1)
                return 0x427;
            return 0x42A;
        }
        return dat_0b48d0 ? 0x3BD : 0x3BE;
    }
    if (encounter_is_pending())
        return 0x3BE;
    return 0x3BB;
}

int dialog_slot08_voice(unsigned short node, unsigned short item)
{
    if (node == (unsigned short)0x3EB)
        return (dat_0b48cf == 0) + 0xE72;
    if (node == (unsigned short)0x42C)
        return 0x3EC;
    if (node == (unsigned short)0x3ED)
        return 0x3B9;
    if (node == (unsigned short)0x3BD)
        return 0x3A2;
    return choice_is_valid(node, item);
}

void dialog_slot08_choices(void)
{
    choice_set_selected(0x8206, 5, dat_0b48b0);
    choice_set_selected(0x8207, 2, dat_0b48b0 && !choice_is_asked(0x8207, 2));
    choice_set_selected(0x8207, 3, dat_0b48b0 && choice_is_asked(0x8207, 2));
    choice_set_selected(0x8207, 4, dat_0b48b0);
    choice_set_selected(0x8207, 5, object_is_absent(0x56) && !object_is_absent(0x51));
    choice_set_selected(0x8207, 6, object_is_absent(0x51));
    choice_set_selected(0x8224, 0, !race_test_flag(0x14, 1));
    choice_set_selected(0x8240, 0, object_is_absent(0x5E) && !race_is_met(8));
    choice_set_selected(0x8240, 10, !race_get_class(8) && race_test_flag(0x12, 1));
    choice_set_selected(0x8240, 11, sub_011fb0());
    choice_set_selected(0x8240, 12, dat_0b488d);
    choice_set_selected(0x822B, 0, !dat_0b48d0);
    choice_set_selected(0x822B, 1, dat_0b48d0);
}

void dialog_slot08_run(unsigned short node)
{
    dialog_slot08_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot08_topic() : node);
}

char *sub_059d40(void)
{
    if (dat_0b48cf)
        return dat_0aaf88;
    return dat_0aafc0;
}

void sub_059d60(void)
{
    if (race_get_dialog_node(8) == (short)4)
        dialog_clip_play(0xA6);
    else
        dialog_clip_play(0xA7);
    dialog_draw_portrait(dialog_portrait_index(8, race_get_dialog_node(8)));
}

void sub_059db0(void)
{
    dat_0b48d1 = 1;
}

void sub_059dc0(void)
{
    dat_0b488d = 1;
}

int sub_059dd0(void)
{
    if (object_test_flag(0x52, 4))
        return 0x3D5;
    return 0x3D3;
}

void sub_059e00(void)
{
    object_consume(0x52);
    queue_schedule_event(sub_011f20, 2);
}

void sub_059e20(void)
{
    system_set_flag(0x52, 1, 0);
    system_mark_visited(0x52);
    planet_mark_explored(0x283);
}

void sub_059e50(void)
{
}

void sub_059e60(void)
{
    dat_0b494b = 1;
    planet_set_flag(dat_0b4852, 0x800, 0);
    if (sub_011fb0())
        race_set_class(8, 0);
    else
        race_set_class(8, 1);
    colony_reset_priority(dat_0b4852, 0);
    queue_schedule_event(sub_012360, 1);
}

void sub_059ec0(void)
{
}

void sub_059ed0(void)
{
    planet_set_flag(dat_0b4852, 0x800, 0);
    race_set_class(8, 1);
}

void sub_059f00(void)
{
    dat_0b48cf = 1;
}

void sub_059f10(void)
{
    race_set_class(8, 0);
}

void sub_059f20(void)
{
    race_set_class(8, 1);
}

void sub_059f60(unsigned short list, unsigned short item)
{
    switch (item) {
    case 1:
        choice_set_selected(list, 2, 1);
        choice_set_selected(list, item, 0);
        break;
    case 2:
        choice_set_selected(list, 3, 1);
        choice_set_selected(list, item, 0);
        break;
    case 3:
        choice_set_selected(list, 4, 1);
        choice_set_selected(list, item, 0);
        break;
    case 4:
        choice_set_selected(list, 5, 1);
        choice_set_selected(list, item, 0);
        break;
    case 6:
    case 7:
    case 8:
        choice_set_selected(list, 7, 1);
        choice_set_selected(list, item, 0);
        break;
    }
}

void sub_059ff0(void)
{
}

void sub_05a000(void)
{
    dat_0b48f6 = 1;
}

void sub_05a010(void)
{
    race_set_met(8);
}

void sub_05a020(unsigned short list, unsigned short item)
{
    if (item == (unsigned short)5)
        dat_0b48d2 = 1;
}

void sub_05a030(unsigned short list, unsigned short item)
{
    if (item >= (unsigned short)2 && item <= (unsigned short)4)
        dat_0b48d2 = 1;
}

void sub_05a050(void)
{
    dat_0b4881 = 1;
}
