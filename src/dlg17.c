/* Dialog of race slot 17, SC3.EXE 0x5DE40-0x5E040. */
#include "dialog.h"

extern short dat_0b4856;
extern char dat_0b488c, dat_0b492b;
extern struct voice_map dat_0dbba8[16];     /* answer -> answer to enable (0xFFFF = none) */
char quests_all_done(void);

unsigned short dialog_slot17_topic(void)
{
    return 0x6D7;
}

void dialog_slot17_choices(void)
{
    choice_set_selected(0x8339, 4, dat_0b488c);
}

void dialog_slot17_run(unsigned short node)
{
    dialog_slot17_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot17_topic() : node);
}

int sub_05dea0(void)
{
    return dat_0b492b ? 0x75D : 0x75E;
}

void sub_05dec0(unsigned short list, unsigned short item)
{
    switch (item) {
    case 0:
        choice_set_selected(list, 1, 1);
        choice_set_selected(list, item, 0);
        break;
    case 1:
        choice_set_selected(list, 3, 1);
        choice_set_selected(list, item, 0);
        break;
    }
}

void sub_05df10(unsigned short list, unsigned short item)
{
    long i;

    for (i = 0; i < 16; i++) {
        if (dat_0dbba8[i].node == item) {
            choice_set_selected(list, item, 0);
            if (dat_0dbba8[i].voice != (unsigned short)0xFFFF)
                choice_set_selected(list, dat_0dbba8[i].voice, 1);
        }
    }
}

void sub_05df70(unsigned short list, unsigned short item)
{
    if (list == 0)
        choice_set_selected(list, item, 0);
}

void sub_05df90(unsigned short list, unsigned short item)
{
    if (list == 0)
        choice_set_selected(list, item, 0);
}

void sub_05dfb0(void)
{
    dat_0b4856 = 2;
}

int sub_05dfc0(void)
{
    if (quests_all_done())
        return 0x6F1;
    return 0x6F3;
}

void sub_05dfe0(void)
{
    object_set_flag(0x58, 0x40, 1);
}

void sub_05e000(void)
{
}

void sub_05e010(void)
{
    object_consume(0x5D);
    race_set_flag(0x10, 1, 1);
}

void sub_05e030(void)
{
    object_consume(0x5A);
}
