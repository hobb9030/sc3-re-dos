/* Dialog of race slot 11, SC3.EXE 0x5A710-0x5BD3A. */
#include <stdio.h>
#include <string.h>
#include "dialog.h"

extern short dat_0b4850, dat_0b4852, dat_0b4856, dat_0b4860;
extern int dat_0b4864;                  /* hint table cursor */
extern char dat_0b4883, dat_0b4887, dat_0b4888, dat_0b488c, dat_0b488d, dat_0b4890, dat_0b4893, dat_0b4894,
            dat_0b4895, dat_0b4899, dat_0b489a, dat_0b489c, dat_0b489d, dat_0b48a0, dat_0b48a1, dat_0b48a9,
            dat_0b48ac, dat_0b48ad, dat_0b48ae, dat_0b48b0, dat_0b48b1, dat_0b48c0, dat_0b48c2, dat_0b48ca,
            dat_0b48ce, dat_0b48d0, dat_0b48d1, dat_0b48d2, dat_0b48dc, dat_0b48de, dat_0b48e3, dat_0b48e5,
            dat_0b48e6, dat_0b48f3, dat_0b4900, dat_0b4901, dat_0b4903, dat_0b490a, dat_0b490e, dat_0b490f,
            dat_0b491d, dat_0b491e, dat_0b4925, dat_0b4948;
extern char dat_0e5750[];               /* text buffer */
struct str49 { char c[49]; };   /* the string at 0xAB624 copied with its length */
extern struct str49 dat_0ab624;
extern char dat_0ab578[], dat_0ab5b8[], dat_0ab658[], dat_0ab65c[], dat_0ab664[], dat_0ab668[];
extern signed char dat_0dba7c[10];      /* races listed by sub_05a8a0 */
extern char *dat_0b35cc[];              /* race names */
extern char *dat_0dbb08[], *dat_0dbb34[], *dat_0dbb70[];

struct hint {
    char (*pred)(void);
    unsigned short (*node)(void);
};
extern struct hint dat_0dba88[16];

int  race_met_count(void);
char race_met_enough(void);
char sub_0104e0(void);
void sub_010c50(void);
char colonies_side5_all_flagged(void);
char sub_011fb0(void);
int  sub_05bc40(void);

unsigned short dialog_slot11_topic(void)
{
    return 0xDA5;
}

void dialog_slot11_choices(void)
{
    choice_set_selected(0x857F, 2, dat_0b4850 != (short)0x2D);
    choice_set_selected(0x8595, 2, dat_0b4860 != (short)-1);
}

void dialog_slot11_run(unsigned short node)
{
    dialog_slot11_choices();
    dialog_run_tree(node == (unsigned short)0xFFFF ? dialog_slot11_topic() : node);
}

void sub_05a7a0(void)
{
    dat_0b4856 = 9;
}

char *sub_05a7b0(void)
{
    sprintf(dat_0e5750, dat_0ab578, cost_get(dat_0b4852));
    return dat_0e5750;
}

void sub_05a7e0(void)
{
    dat_0b4856 = 0x14;
}

void sub_05a7f0(void)
{
    dat_0b488d = 1;
}

void sub_05a800(void)
{
    dat_0b4856 = 0x12;
}

char *sub_05a810(void)
{
    return dat_0e5750;
}

void sub_05a820(void)
{
    dat_0b48ce = 1;
}

void sub_05a830(void)
{
    system_set_flag(0x7A, 1, 0);
    system_mark_visited(0x7A);
    planet_mark_explored(0x3A9);
}

void sub_05a860(void)
{
    object_consume(0x5C);
}

char *sub_05a870(void)
{
    sprintf(dat_0e5750, dat_0ab5b8, 13 - race_met_count());
    return dat_0e5750;
}

char *sub_05a8a0(void)
{
    int n = 0, last;
    unsigned i;

    for (i = 0; i < 10; i++) {
        if (!race_test_flag(dat_0dba7c[i], 1)) {
            last = i;
            n++;
        }
    }
    *(struct str49 *)dat_0e5750 = dat_0ab624;   /* strcpy() of a literal in the original */
    for (i = 0; i < 10; i++) {
        if (!race_test_flag(dat_0dba7c[i], 1)) {
            if (n > 1 && i == last)
                strcat(dat_0e5750, n > 2 ? dat_0ab658 : dat_0ab65c);
            strcat(dat_0e5750, dat_0b35cc[dat_0dba7c[i]]);
            if (n > 2 && (int)i < last)
                strcat(dat_0e5750, dat_0ab664);
        }
    }
    strcat(dat_0e5750, dat_0ab668);
    return dat_0e5750;
}

unsigned short sub_05aa20(void)
{
    if (!sub_0104e0()) {
        if (!race_test_flag(10, 1))
            return 0xD2F;
        if (!race_test_flag(22, 1))
            return 0xD30;
        if (!race_test_flag(23, 1))
            return 0xD34;
        if (!race_test_flag(26, 1))
            return 0xD31;
        if (!race_test_flag(15, 1))
            return 0xD35;
        if (!race_test_flag(19, 1))
            return 0xD32;
        if (!race_test_flag(25, 1))
            return 0xD37;
        if (!race_test_flag(24, 1))
            return 0xD33;
        if (!race_test_flag(1, 1))
            return 0xD36;
        return 0xFFFF;
    }
    if (queue_is_scheduled(sub_010c50))
        return 0xD2E;
    if (system_test_flag(0x5E, 0x80) && !dat_0b4893)
        return 0xD38;
    if (!dat_0b48ae && object_is_absent(0x3B))
        return 0xD3A;
    if (system_test_flag(0x2D, 0x80)) {
        if (!dat_0b4894)
            return 0xD3B;
        if (!choice_is_asked(0x77A, 0))
            return 0xD39;
        return 0xFFFF;
    }
    if (race_test_flag(22, 2) && !dat_0b490e)
        return 0xD3C;
    if (race_get_class(22) == (char)2 && !choice_is_asked(0xA0B, 0))
        return 0xD3D;
    return 0xFFFF;
}

unsigned short sub_05ac00(void)
{
    if (dat_0b491d && !choice_is_asked(0x8450, 5) && !choice_is_asked(0xD48, 0))
        return 0xD48;
    if (race_test_flag(24, 2))
        return 0xD4E;
    if (choice_is_asked(0x33, 0) && !race_test_flag(6, 1))
        return 0xD4F;
    if (system_test_flag(0x75, 0x80) && !dat_0b4895)
        return 0xD50;
    if (dat_0b48f3 && !choice_is_asked(0x8450, 4))
        return 0xD51;
    if (choice_is_asked(0x4D5, 0) && !choice_is_asked(0x8E9, 0))
        return 0xD88;
    return 0xFFFF;
}

char sub_05acf0(void)
{
    return dat_0b4888 && !dat_0b4887;
}

unsigned short sub_05ad10(void)
{
    if (choice_is_asked(0x42, 0) && !choice_is_asked(0x83B4, 3))
        return 0xD3E;
    if (!object_test_flag(0x4D, 4)) {
        if (dat_0b4925)
            return 0xD3F;
        return 0xFFFF;
    }
    if (!object_test_flag(0x4D, 0x40)) {
        if (!choice_is_asked(0x84A9, 1) && !dat_0b4903)
            return 0xD40;
        if (!dat_0b4903 && !choice_is_asked(0x8D5, 0))
            return 0xD41;
        if (!object_test_flag(0x60, 4))
            return 0xD42;
        if (!object_test_flag(0x62, 4))
            return 0xD43;
        if (!object_test_flag(0x61, 4))
            return 0xD44;
        return 0xD45;
    }
    if (dat_0b4887)
        return 0xFFFF;
    if (!choice_is_asked(0x84A9, 2) && !choice_is_asked(0x84A9, 3))
        return 0xD46;
    if ((choice_is_asked(0x84A9, 2) || choice_is_asked(0x84A9, 3)) && !choice_is_asked(0xD47, 0))
        return 0xD47;
    if (object_is_absent(0x4D) && object_test_flag(0x4D, 0x80))
        return 0xD46;
    return 0xFFFF;
}

char sub_05aec0(void)
{
    return dat_0b491e && !choice_is_asked(0x6AA, 0);
}

unsigned short sub_05aef0(void)
{
    if (!choice_is_asked(0x6A9, 0))
        return 0xD49;
    if (!choice_is_asked(0x6AB, 0))
        return 0xD4A;
    if (!choice_is_asked(0x6AA, 0) && !choice_is_asked(0xD4B, 0))
        return 0xD4B;
    return 0xFFFF;
}

char sub_05af50(void)
{
    return dat_0b48ac && !choice_is_asked(0x4B2, 0);
}

unsigned short sub_05af80(void)
{
    if (object_is_absent(0x54) && dat_0b489a)
        return 0xD4C;
    if (choice_is_asked(0xB3, 0) && !choice_is_asked(0x4B2, 0))
        return 0xD4D;
    return 0xFFFF;
}

char sub_05afd0(void)
{
    return choice_is_asked(0xD0F, 0) && !dat_0b4900;
}

unsigned short sub_05b000(void)
{
    if (!choice_is_asked(0xA7C, 0))
        return 0xD52;
    if (!choice_is_asked(0x81A1, 5))
        return 0xD53;
    if (!dat_0b48ca)
        return 0xD54;
    if (dat_0b48ce && !choice_is_asked(0x8450, 7))
        return 0xD55;
    if (object_is_absent(0x4C))
        return 0xD56;
    if (dat_0b4900 && !dat_0b4901)
        return 0xD58;
    return 0xFFFF;
}

char sub_05b0a0(void)
{
    return dat_0b48c2 && !colonies_side5_all_flagged() && !choice_is_asked(0xD5B, 0);
}

unsigned short sub_05b0d0(void)
{
    if (!choice_is_asked(0x8153, 2))
        return 0xD59;
    if (!dat_0b48c0)
        return 0xD5A;
    if (!colonies_side5_all_flagged())
        return 0xD5B;
    return 0xFFFF;
}

char sub_05b120(void)
{
    return dat_0b48d1 && race_get_class(8) && choice_is_asked(0x80E6, 6);
}

unsigned short sub_05b160(void)
{
    if (!dat_0b48b0)
        return 0xD5C;
    if (!dat_0b48d2 && !choice_is_asked(0xD5D, 0))
        return 0xD5D;
    if (!choice_is_asked(0xA29, 0))
        return 0xD5E;
    if (!choice_is_asked(0x5EF, 0))
        return 0xD60;
    if (!race_test_flag(28, 0x40))
        return 0xD61;
    if (!choice_is_asked(0x855C, 0))
        return 0xD62;
    if (!object_test_flag(0x56, 4))
        return 0xD63;
    if (!object_test_flag(0x52, 4))
        return 0xD64;
    if (!object_test_flag(0x5F, 4) && dat_0b4948)
        return 0xD65;
    if (!choice_is_asked(0xCF5, 0) && object_is_absent(0x51) && object_is_absent(0x5F))
        return 0xD66;
    if (dat_0b48d0 && !sub_011fb0())
        return 0xD67;
    if (sub_011fb0() && race_get_class(8) && !choice_is_asked(0xD68, 0))
        return 0xD68;
    return 0xFFFF;
}

char sub_05b2d0(void)
{
    return choice_is_asked(0x490, 0) && !object_test_flag(0x4B, 4);
}

unsigned short sub_05b300(void)
{
    if (!system_test_flag(0x16, 2))
        return 0xD69;
    if (!dat_0b48e5 && dat_0b4850 == (short)0x81)
        return 0xD6A;
    if (!object_test_flag(0x63, 4) && choice_is_asked(0x611, 0))
        return 0xD6B;
    if (!dat_0b48e3 && object_is_absent(0x63))
        return 0xD6C;
    return 0xFFFF;
}

char sub_05b390(void)
{
    return race_get_class(22) == (char)2 && race_test_flag(2, 0x40) && !dat_0b490f && race_get_class(2);
}

unsigned short sub_05b3e0(void)
{
    if (!dat_0b489c)
        return 0xD6D;
    if (!dat_0b48a9)
        return 0xD6E;
    if (!dat_0b48dc && !dat_0b489d)
        return 0xD6F;
    if (!dat_0b48a1 && dat_0b4900)
        return 0xD70;
    if (dat_0b48a1 && !choice_is_asked(0xF8, 0))
        return 0xD71;
    if (dat_0b48a1 && dat_0b489d && choice_is_asked(0xF8, 0) && !planet_test_flag(0x156, 2))
        return 0xD72;
    if (!object_test_flag(0x41, 4) && choice_is_asked(0x11B, 0))
        return 0xD73;
    if (race_test_flag(14, 0x40)) {
        if (!dat_0b48de && object_is_absent(0x41))
            return 0xD74;
        if (!choice_is_asked(0x13A, 0))
            return 0xD75;
        if (dat_0b4852 != (short)0x156 && !choice_is_asked(0x13C, 0) && !choice_is_asked(0xD76, 0))
            return 0xD76;
        if (race_get_class(2))
            return 0xD77;
        if (!dat_0b48a0)
            return 0xD78;
        if (!dat_0b490f)
            return 0xD79;
    }
    return 0xFFFF;
}

char sub_05b580(void)
{
    return race_test_flag(18, 1);
}

unsigned short sub_05b5a0(void)
{
    if (!planet_test_flag(0x53, 4))
        return 0xD7A;
    if (!planet_test_flag(0xDB, 4))
        return 0xD7B;
    if (!planet_test_flag(0x177, 4))
        return 0xD7C;
    if (!planet_test_flag(0x19B, 4))
        return 0xD7D;
    if (!planet_test_flag(0x202, 4))
        return 0xD7E;
    if (!planet_test_flag(0x235, 4))
        return 0xD7F;
    if (!planet_test_flag(0x285, 4))
        return 0xD80;
    if (!planet_test_flag(0x2D3, 4))
        return 0xD81;
    if (!planet_test_flag(0x314, 4))
        return 0xD82;
    if (object_is_absent(0x53) && object_is_absent(0x44) && object_is_absent(0x45) && object_get(0x53)->amount != 100)
        return 0xDA8;
    return 0xFFFF;
}

char sub_05b6e0(void)
{
    return sub_011fb0() && !object_test_flag(0x57, 4);
}

unsigned short sub_05b710(void)
{
    if (!planet_test_flag(0x53, 4))
        return 0xD83;
    if (system_test_flag(0x52, 1))
        return 0xD84;
    if (!planet_test_flag(0x283, 4) && choice_is_asked(0x424, 0))
        return 0xD85;
    if (object_is_absent(0x45)) {
        if (!object_test_flag(0x3E, 4))
            return 0xD86;
        if (!object_test_flag(0x57, 4))
            return 0xD87;
    }
    return 0xFFFF;
}

char sub_05b7c0(void)
{
    return object_is_absent(0x49) && object_is_absent(0x40) && object_is_absent(0x4B) && object_is_absent(0x57);
}

unsigned short sub_05b800(void)
{
    if (!choice_is_asked(0xCFB, 0))
        return 0xD89;
    if (!dat_0b4899)
        return 0xD8A;
    if (object_is_absent(0x4B))
        return 0xD8B;
    return 0xFFFF;
}

char sub_05b850(void)
{
    return dat_0b488c && object_is_absent(0x3E) && !choice_is_asked(0xD93, 0);
}

unsigned short sub_05b880(void)
{
    if (dat_0b4883 && !choice_is_asked(0x229, 0))
        return 0xD8D;
    if (!object_is_absent(0x38) && !object_test_flag(0x38, 4) && dat_0b48b1 && choice_is_asked(0x23B, 0))
        return 0xD8E;
    if (!choice_is_asked(0x6D7, 0) && object_is_absent(0x65))
        return 0xD8F;
    if (choice_is_asked(0x82E5, 0) && !choice_is_asked(0xD90, 0))
        return 0xD90;
    if (!object_test_flag(0x55, 4))
        return 0xD91;
    if (object_is_absent(0x55) && (choice_is_asked(0x306, 0) || planet_test_flag(0x86, 4)))
        return 0xD92;
    if (dat_0b48ad)
        return 0xD93;
    return 0xFFFF;
}

char sub_05b9a0(void)
{
    return object_test_flag(0x3A, 4) && !dat_0b4887;
}

unsigned short sub_05b9d0(void)
{
    if (!race_get_class(26) && !choice_is_asked(0xD8C, 0))
        return 0xD8C;
    if (choice_is_asked(0x68, 0)) {
        if (!race_test_flag(27, 0x40))
            return 0xD94;
        if (!race_get_class(27)) {
            if (!race_test_flag(14, 1) && !dat_0b48e6 && object_is_absent(0x4F))
                return 0xD95;
            if (!choice_is_asked(0x667, 0) && object_is_absent(0x4E))
                return 0xD96;
            if (object_is_absent(0x59) && !object_test_flag(0x4D, 0x80))
                return 0xD98;
            if (!dat_0b4887 && object_test_flag(0x4D, 0x80))
                return 0xD99;
        }
    }
    return 0xFFFF;
}

char sub_05bae0(void)
{
    return system_test_flag(0x7A, 4);
}

unsigned short sub_05bb00(void)
{
    if (!system_test_flag(0x82, 2))
        return 0xD9A;
    if (!object_test_flag(0x39, 4))
        return 0xD9B;
    if (!dat_0b490a)
        return 0xD9C;
    if (!choice_is_asked(0x998, 0))
        return 0xD9D;
    if (!system_test_flag(0x83, 2) && choice_is_asked(0xD1B, 0))
        return 0xD9F;
    if (object_is_absent(0x53) && object_is_absent(0x44) && object_is_absent(0x45)) {
        if (object_get(0x53)->amount != 100)
            return 0xD9E;
        if (dat_0b4852 == (short)0x3F5)
            return 0xDA1;
        return 0xDA0;
    }
    if (dat_0b4890) {
        if (!race_test_flag(9, 0x40))
            return 0xDA2;
        if (!object_is_absent(0x5E))
            return 0xDA3;
        if (!race_met_enough())
            return 0xDA4;
        return 0xDA5;
    }
    return 0xFFFF;
}

int sub_05bc40(void)
{
    if (++dat_0b4864 == 16)
        dat_0b4864 = 0;
    return dat_0b4864;
}

unsigned short sub_05bc70(void)
{
    int start = dat_0b4864, i = start;
    unsigned short node = 0xFFFF;

    do {
        sub_05bc40();
        if (!dat_0dba88[i].pred || (dat_0dba88[i].pred && dat_0dba88[i].pred())) {
            node = dat_0dba88[i].node();
            if (node != (unsigned short)0xFFFF)
                return node;
        }
        i = dat_0b4864;
        if (i == start)
            break;
    } while (node == (unsigned short)0xFFFF);
    return 0xDA5;
}

short sub_05bcd0(void)
{
    return dat_0b4860;
}

char *sub_05bce0(void)
{
    return dat_0dbb08[(unsigned)sub_06171c() % 11];
}

char *sub_05bd00(void)
{
    return dat_0dbb34[(unsigned)sub_06171c() % 15];
}

char *sub_05bd20(void)
{
    return dat_0dbb70[(unsigned)sub_06171c() % 12];
}
