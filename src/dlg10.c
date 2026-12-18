/* Dialog of race slot 10, SC3.EXE 0x5A130-0x5A710. */
#include "dialog.h"

extern short dat_0b4852, dat_0b4856;
extern char dat_0b4883, dat_0b4886, dat_0b488c, dat_0b488d, dat_0b4891, dat_0b4894, dat_0b4895, dat_0b48cc,
            dat_0b48f6, dat_0b491c, dat_0b491d, dat_0b491e, dat_0b491f, dat_0b4948, dat_0b4949, dat_0b494a,
            dat_0b494b, dat_0b494e;
extern unsigned short dat_0dba64[4];
extern char *dat_0dba6c[4];
void sub_011ec0(void);
void sub_012740(void);
void sub_012760(void);
void sub_012780(void);

unsigned short dialog_slot10_topic(void)
{
    unsigned short node = 0xFFFF;

    if (!planet_test_flag(dat_0b4852, 0x2000)) {
        planet_mark_explored(0x1CD);
        if (dat_0b4852 != (short)0x1CD) {
            node = 0x453;
        } else {
            planet_set_flag(dat_0b4852, 0x2000, 1);
            node = 0x454;
        }
    } else if (encounter_is_none()) {
        node = 0x459;
    }
    return node;
}

void dialog_slot10_choices(void)
{
    choice_set_selected(0x8258, 2, dat_0b4891 && encounter_is_none());
    choice_set_selected(0x8258, 3, dat_0b488d);
    choice_set_selected(0x8258, 4, object_is_absent(0x5E) && !race_is_met(10));
}

void dialog_slot10_run(unsigned short node)
{
    dialog_slot10_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot10_topic() : node);
}

unsigned short sub_05a250(void)
{
    return dat_0dba64[sub_06171c() % 4];
}

unsigned short sub_05a270(void)
{
    unsigned short node;

    switch (object_get(0x53)->amount) {
    case 10:
        node = 0x4E4;
        break;
    case 20:
        node = 0x4E5;
        break;
    case 30:
        node = 0x4E6;
        break;
    case 40:
        node = 0x4E7;
        break;
    case 50:
        node = 0x4E8;
        break;
    case 60:
        node = 0x4E9;
        break;
    case 70:
        node = 0x4EA;
        break;
    case 80:
        node = 0x4EB;
        break;
    case 90:
        node = 0x4EC;
        break;
    case 100:
        node = 0x4ED;
        break;
    }
    return node;        /* undefined for other amounts, as in the original */
}

int sub_05a340(void)
{
    return 0x4EE;
}

int sub_05a350(void)
{
    if (object_is_absent(0x65))
        return 0x8270;
    return sub_05a250();
}

void sub_05a370(void)
{
    dat_0b4886 = 1;
    object_mark_used(0x65);
    object_mark_used(0x38);
    queue_schedule_event(sub_012740, 0);
    dialog_end();
}

void sub_05a3a0(void)
{
    queue_schedule_event(sub_012760, 0);
    dialog_end();
}

int sub_05a3c0(void)
{
    return object_test_flag(0x5A, 0x40) ? 0x547 : 0x546;
}

void sub_05a3f0(void)
{
    if (race_get_dialog_node(10) == (short)3)
        dialog_clip_play(0xE4);
    else
        dialog_clip_play(0xCF);
    dialog_draw_portrait(dialog_portrait_index(10, race_get_dialog_node(10)));
    dat_0b4856 = 8;
}

void sub_05a440(void)
{
    object_consume(0x3B);
}

void sub_05a450(void)
{
    dat_0b488d = 1;
}

void sub_05a460(void)
{
    dat_0b491f = 1;
}

void sub_05a470(void)
{
    object_consume(0x58);
}

void sub_05a480(void)
{
    system_set_flag(0x16, 1, 0);
    system_mark_visited(0x16);
    planet_mark_explored(0xA4);
    queue_schedule_event(sub_011ec0, 0);
}

void sub_05a4c0(void)
{
    dat_0b491c = 1;
}

void sub_05a4d0(void)
{
    planet_mark_explored(0x5C);
    planet_mark_explored(0x3C6);
}

void sub_05a4f0(void)
{
    object_consume(0x4D);
}

void sub_05a500(void)
{
    object_consume(0x49);
    object_consume(0x3C);
}

void sub_05a520(void)
{
    dat_0b491e = 1;
}

void sub_05a530(void)
{
    object_consume(0x3A);
}

void sub_05a540(void)
{
    dat_0b491d = 1;
}

void sub_05a550(void)
{
    dat_0b48f6 = 1;
}

void sub_05a560(void)
{
    dat_0b4949 = 1;
    object_consume(0x56);
}

void sub_05a580(void)
{
    dat_0b4948 = 1;
}

void sub_05a590(void)
{
    dat_0b494b = 1;
}

void sub_05a5a0(void)
{
    dat_0b494a = 1;
    queue_schedule_event(sub_012780, 0);
}

void sub_05a5c0(void)
{
}

void sub_05a5d0(void)
{
    dat_0b4883 = 1;
    digsite_set_flag(digsite_find_by_planet(0x53), 1, 1);
}

void sub_05a600(void)
{
    digsite_set_flag(digsite_find_by_planet(0xDB), 1, 1);
}

void sub_05a620(void)
{
    dat_0b488c = 1;
}

void sub_05a630(void)
{
}

void sub_05a640(void)
{
    dat_0b48cc = 1;
}

void sub_05a650(void)
{
    object_consume(0x63);
}

void sub_05a660(void)
{
    object_consume(0x41);
}

void sub_05a670(void)
{
    object_consume(0x4F);
}

void sub_05a680(void)
{
    object_consume(0x4E);
}

void sub_05a690(void)
{
    dat_0b494e = 1;
}

int sub_05a6a0(void)
{
    if (object_test_flag(0x54, 0x40))
        return 0x4AC;
    return 0x4AE;
}

void sub_05a6d0(void)
{
    race_set_met(10);
}

char *sub_05a6e0(void)
{
    return dat_0dba6c[sub_06171c() & 3];
}

int sub_05a6f0(void)
{
    if (dat_0b4894 || dat_0b4895)
        return 0x825F;
    return 0x496;
}
