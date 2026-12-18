/* Dialog of race slot 27 (race 28), SC3.EXE 0x5FDA0-0x601B0. */
#include "dialog.h"

extern char dat_0b488d, dat_0b4948, dat_0b4949, dat_0b494a, dat_0b494b, dat_0b494d, dat_0b494e;
extern struct voice_map dat_0dbc04[8];
void sub_011e50(void);
void sub_011f80(void);
void sub_0126e0(void);

unsigned short dialog_slot27_topic(void)
{
    if (!planet_test_flag(0x3D8, 0x2000)) {
        planet_set_flag(0x3D8, 0x2000, 1);
        return 0xC8D;
    }
    if (dat_0b494d)
        return 0xCB1;
    if (race_get_class(28)) {
        if (dat_0b494b)
            return 0xCF1;
        return 0xCEF;
    }
    if (dat_0b494b)
        return 0xCF1;
    return 0xCC1;
}

short dialog_slot27_voice(unsigned short node, unsigned short item)
{
    long i;

    for (i = 0; i < 8; i++)
        if (dat_0dbc04[i].node == node)
            return dat_0dbc04[i].voice;
    return choice_is_valid(node, item);
}

void dialog_slot27_choices(void)
{
    choice_set_selected(0x855C, 0, !dat_0b4949);
    choice_set_selected(0x855C, 2, dat_0b488d);
    choice_set_selected(0x855C, 1, 1);
    choice_set_selected(0x855C, 3, dat_0b4949 && !dat_0b4948 && !choice_is_asked(0x855C, 3));
    choice_set_selected(0x855C, 4, dat_0b4948 && !choice_is_asked(0x855C, 4));
    choice_set_selected(0x855C, 5, dat_0b494a && !choice_is_asked(0x855C, 5));
    choice_set_selected(0x855C, 6, dat_0b494e);
    choice_set_selected(0x855C, 7, choice_is_asked(0x521, 0) && !object_is_absent(0x65) && !object_test_flag(0x65, 4));
    choice_set_selected(0x855C, 8, object_is_absent(0x5E) && !race_is_met(28));
}

void dialog_slot27_run(unsigned short node)
{
    dialog_slot27_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot27_topic() : node);
}

void sub_060030(void)
{
    dat_0b494d = 1;
}

void sub_060040(void)
{
    dat_0b494d = 0;
    race_set_class(28, 0);
}

void sub_060060(void)
{
    race_set_class(28, 1);
}

void sub_060080(unsigned short list, unsigned short item)
{
    if (item != (unsigned short)9)
        choice_set_selected(list, item, 0);
}

void sub_0600a0(void)
{
    queue_schedule_event(sub_011e50, 1);
}

void sub_0600c0(unsigned short list, unsigned short item)
{
    if (item == (unsigned short)2) {
        choice_set_selected(list, item, 0);
        choice_set_selected(list, 3, 1);
    }
}

void sub_0600f0(void)
{
    object_consume(0x5F);
}

void sub_060100(void)
{
    object_mark_used(0x57);
    object_mark_used(0x3C);
    queue_schedule_event(sub_011f80, 1);
}

void sub_060130(void)
{
    object_set_flag(0x57, 0x40, 1);
    object_consume(0x57);
    object_consume(0x40);
}

void sub_060160(void)
{
    object_consume(0x65);
}

void sub_060170(void)
{
    system_mark_visited(0x7F);
}

void sub_060180(void)
{
    queue_schedule_event(sub_0126e0, 3);
}

void sub_0601a0(void)
{
    race_set_met(28);
}
