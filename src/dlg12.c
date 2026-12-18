/* Dialog of race slot 12, SC3.EXE 0x5BD40-0x5BDF3. */
#include "dialog.h"

extern unsigned dat_0b48d4;         /* topic counter */
extern unsigned char dat_0b4920;

unsigned short dialog_slot12_topic(void)
{
    switch (dat_0b48d4++) {
    case 0:
        return 0x558;
    case 1:
        return 0x55B;
    default:
        return 0x55E;
    }
}

void dialog_slot12_choices(void)
{
    choice_set_selected(0x8278, 6, dat_0b4920);
    choice_set_selected(0x8278, 7, race_test_flag(12, 1) && race_get_class(12) == (char)2);
}

void dialog_slot12_run(unsigned short node)
{
    dialog_slot12_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot12_topic() : node);
}
