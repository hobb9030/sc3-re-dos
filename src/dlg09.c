/* Dialog of race slot 9, SC3.EXE 0x5A060-0x5A130. */
#include "dialog.h"

extern short dat_0b4856;
void sub_010bc0(void);

unsigned short dialog_slot09_topic(void)
{
    unsigned short node = 0xFFFF;

    if (!race_test_flag(9, 8)) {
        race_set_flag(9, 8, 1);
        node = 0x42D;
    }
    return node;
}

void dialog_slot09_choices(void)
{
}

void dialog_slot09_run(unsigned short node)
{
    dialog_slot09_choices();     /* empty: wcc386 drops the call, not the register save */
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot09_topic() : node);
}

void sub_05a0d0(unsigned short list, unsigned short item)
{
    choice_set_selected(list, item, 0);
}

void sub_05a0f0(void)
{
    queue_schedule_event(sub_010bc0, 1);
}

void dialog_slot09_set_met(void)
{
    race_set_met(9);
}

void sub_05a120(void)
{
    dat_0b4856 = 0x15;
}
