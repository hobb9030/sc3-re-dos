/* Dialog of race slot 4, SC3.EXE 0x58B90-0x58FB0 (dialog_slot04_topic at 0x58AE0: wip/dlg04tp.c). */
#include "dialog.h"

extern char dat_0b4880, dat_0b4881, dat_0b4883, dat_0b4885, dat_0b488c, dat_0b488d, dat_0b4891, dat_0b48aa,
            dat_0b48ab, dat_0b48ac, dat_0b48ae, dat_0b48af, dat_0b48b0, dat_0b48b1, dat_0b48b4, dat_0b48d1,
            dat_0b48dd;
extern unsigned short dat_0b48b2;               /* remembered node */
extern short dat_0b4854;
extern struct voice_map dat_0db9dc[17];
extern unsigned short dat_0dba20[8];            /* node chain */
void sub_011010(void);
void sub_011d40(void);
void sub_013cb0(void);
void sub_013cf0(void);

unsigned short dialog_slot04_topic(void);       /* still original code: wip/dlg04tp.c */

short dialog_slot04_voice(unsigned short node, unsigned short item)
{
    long i;

    for (i = 0; i < 17; i++)
        if (dat_0db9dc[i].node == node)
            return dat_0db9dc[i].voice;
    return choice_is_valid(node, item);
}

void dialog_slot04_choices(void)
{
    choice_set_selected(0x80E6, 4, dat_0b48dd);
    choice_set_selected(0x80E6, 5, !choice_is_asked(0x80E6, 5) && dat_0b4885);
    choice_set_selected(0x80E6, 6, !choice_is_asked(0x80E6, 6) && dat_0b48d1);
    choice_set_selected(0x80E6, 7, !choice_is_asked(0x80E6, 7) && dat_0b48b0);
    choice_set_selected(0x80E6, 8, !choice_is_asked(0x80E6, 8) && dat_0b4883);
    choice_set_selected(0x80E6, 10, dat_0b48aa);
    choice_set_selected(0x80E6, 9, !choice_is_asked(0x80E6, 9) && dat_0b4883 && dat_0b488c && dat_0b48b1
                        && !dat_0b48aa);
    choice_set_selected(0x810D, 9, object_test_flag(0x63, 0x10));
}

void dialog_slot04_after(void)
{
    long i;

    if (dat_0b48af) {
        for (i = 0; i < 7; i++) {
            if (dat_0b48b2 == dat_0dba20[i]) {
                if (dat_0b48b2 == (unsigned short)0x157)
                    dat_0b48af = 0;
                else
                    dat_0b48b2 = dat_0dba20[i + 1];
            }
        }
    }
}

void dialog_slot04_run(unsigned short node)
{
    dialog_slot04_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot04_topic() : node);
    dialog_slot04_after();
}

void sub_058dd0(void)
{
    dat_0b48ae = 1;
}

void sub_058de0(void)
{
    object_consume(0x54);
    queue_schedule_event(sub_011d40, 0x14);
    fleet_destroy(encounter_get_fleet());
}

void sub_058e10(void)
{
    queue_schedule_event(sub_011d40, 10);
    fleet_destroy(encounter_get_fleet());
}

void sub_058e30(void)
{
    dat_0b48b1 = 1;
}

void sub_058e40(void)
{
    dat_0b48aa = 1;
}

void sub_058e50(void)
{
    object_consume(0x38);
    queue_schedule_event(sub_011010, 0x14);
}

void sub_058e70(unsigned short list, unsigned short item)
{
    if (item == (unsigned short)9) {
        choice_set_selected(list, item, 0);
        choice_set_selected(list, 10, 1);
    }
}

void sub_058ea0(void)
{
    object_consume(0x55);
}

int sub_058eb0(void)
{
    return (dat_0b4854 == (short)0x17C) + 0x80C9;
}

int sub_058ed0(void)
{
    return (object_is_absent(0x63) == 0) + 0x263;
}

void sub_058ef0(void)
{
    dialog_clip_play(0x262);
    sub_013cb0();
    set_viewport(0, 0);
    show_message_by_id(0x392);
    sub_013cf0();
    fleet_destroy(encounter_get_fleet());
    dat_0b48aa = 1;
}

void sub_058f30(void)
{
    dat_0b48ac = 1;
}

void sub_058f40(void)
{
    dat_0b48ab = 1;
}

void sub_058f50(void)
{
    dat_0b4891 = 1;
}

void sub_058f60(void)
{
    dat_0b488d = 1;
}

void sub_058f70(void)
{
    dat_0b48b0 = 1;
}

void sub_058f80(unsigned short list, unsigned short item)
{
    if (item != (unsigned short)3)
        choice_set_selected(list, item, 0);
}

void sub_058fa0(void)
{
    dat_0b4881 = 1;
}
