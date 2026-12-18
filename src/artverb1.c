/* SC3.EXE 0x29C30-0x2A93F: fleet_has_ship_type_14, obj_verb_icom_examine, obj_verb_icom_talk,
   assemble_sentience_collector, obj_verb_ebon_hinge_examine, obj_verb_ebon_hinge_assemble,
   obj_verb_thresher_examine, obj_verb_thresher_assemble, obj_verb_collator_examine, sub_029e70,
   sub_029ed0, sub_029f00, sub_029f60, sub_029f90, repair_ultron, obj_verb_sheath_examine,
   obj_verb_ultron_fix, obj_verb_flange_examine, sub_02a1d0, obj_verb_crystal_examine, sub_02a260,
   sub_02a2c0, sub_02a2f0, sub_02a320, sub_02a350, sub_02a3c0, artifact_revive, sub_02a480,
   sub_02a4b0, sub_02a4e0, sub_02a510, sub_02a530, sub_02a570, sub_02a5e0, sub_02a620, sub_02a650,
   sub_02a6c0, sub_02a6f0, artifact_skim_rainbow_world, sub_02a770, sub_02a7a0, sub_02a820,
   sub_02a850, sub_02a8d0, sub_02a910. */
#include "artverb.h"

char fleet_has_ship_type_14(void)
{
    struct ship *s;

    for (s = fleet_ship_next(0, 0); s; s = fleet_ship_next(0, s))
        if (s->type == (unsigned char)20)
            return 1;
    return 0;
}

char *obj_verb_icom_examine(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a7120);
        return 0;
    }
    return 0;
}

char *obj_verb_icom_talk(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a713c;
    case 1:
        race_dialog_start(11, 0xD2B);
        return 0;
    }
    return 0;
}

void assemble_sentience_collector(void)
{
    object_mark_used(100);
    object_mark_used(0x5B);
    object_mark_used(0x5C);
    object_mark_used(0x5D);
    text_printf(dat_0a7144);
    object_consume(0x5E);
    sub_015fd0(0);
    race_dialog_start(10, 0x550);
}

char *obj_verb_ebon_hinge_examine(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a7250);
        return 0;
    }
    return 0;
}

char *obj_verb_ebon_hinge_assemble(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (object_is_absent(100) && object_is_absent(0x5B) && object_is_absent(0x5C) && object_is_absent(0x5D))
            return dat_0a728c;
        return dat_0a7298;
    case 1:
        assemble_sentience_collector();
        return 0;
    }
    return 0;
}

char *obj_verb_thresher_examine(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        dialog_run_nested(10, 0x54C);
        return 0;
    }
    return 0;
}

char *obj_verb_thresher_assemble(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (object_is_absent(100) && object_is_absent(0x5B) && object_is_absent(0x5C) && object_is_absent(0x5D))
            return dat_0a728c;
        return dat_0a7298;
    case 1:
        assemble_sentience_collector();
        return 0;
    }
    return 0;
}

char *obj_verb_collator_examine(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a72a4);
        return 0;
    }
    return 0;
}

char *sub_029e70(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (object_is_absent(100) && object_is_absent(0x5B) && object_is_absent(0x5C) && object_is_absent(0x5D))
            return dat_0a728c;
        return dat_0a7298;
    case 1:
        assemble_sentience_collector();
        return 0;
    }
    return 0;
}

char *sub_029ed0(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a72e8);
        return 0;
    }
    return 0;
}

char *sub_029f00(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (object_is_absent(100) && object_is_absent(0x5B) && object_is_absent(0x5C) && object_is_absent(0x5D))
            return dat_0a728c;
        return dat_0a7298;
    case 1:
        assemble_sentience_collector();
        return 0;
    }
    return 0;
}

char *sub_029f60(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a7344);
        return 0;
    }
    return 0;
}

char *sub_029f90(unsigned char mode)
{
    struct fleet *f;
    struct ship *s;
    int i;

    switch (mode) {
    case 0:
        if (object_test_flag(0x58, 0x40) && !object_test_flag(0x58, 0x80)) {
            for (i = 0; i < fleet_count(); i++) {
                f = fleet_get(i);
                if (f && f->system == current_system && fleet_get_ship_race(i) == (signed char)15)
                    return dat_0a73a8;
            }
        }
        return dat_0a73b4;
    case 1:
        text_printf(dat_0a73c0);
        for (i = 0; i < fleet_count(); i++) {
            f = fleet_get(i);
            if (f && f->system == current_system && fleet_get_ship_race(i) == (signed char)15) {
                fleet_set_side(i, 0);
                for (s = f->ships; s; s = s->next)
                    s->type = 7;
            }
            colony_set_race(orbit_planet, 7);
            colony_reset_priority(orbit_planet, 0);
            object_set_flag(0x58, 0x80, 1);
        }
        return 0;
    }
    return 0;
}

void repair_ultron(void)
{
    object_mark_used(0x60);
    object_mark_used(0x61);
    object_mark_used(0x62);
    text_printf(dat_0a7410);
    sub_015fd0(0);
    race_dialog_start(10, 0x4CE);
    object_set_flag(0x4D, 0x40, 1);
}

char *obj_verb_sheath_examine(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a74f4);
        return 0;
    }
    return 0;
}

char *obj_verb_ultron_fix(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (!object_is_absent(0x4D))
            return dat_0a7540;
        if (object_is_absent(0x60) && object_is_absent(0x61) && object_is_absent(0x62))
            return dat_0a7548;
        return dat_0a7558;
    case 1:
        repair_ultron();
        return 0;
    }
    return 0;
}

char *obj_verb_flange_examine(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a756c);
        return 0;
    }
    return 0;
}

char *sub_02a1d0(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (!object_is_absent(0x4D))
            return dat_0a7540;
        if (object_is_absent(0x60) && object_is_absent(0x61) && object_is_absent(0x62))
            return dat_0a7548;
        return dat_0a7558;
    case 1:
        repair_ultron();
        return 0;
    }
    return 0;
}

char *obj_verb_crystal_examine(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a75bc);
        return 0;
    }
    return 0;
}

char *sub_02a260(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (!object_is_absent(0x4D))
            return dat_0a7540;
        if (object_is_absent(0x60) && object_is_absent(0x61) && object_is_absent(0x62))
            return dat_0a7548;
        return dat_0a7558;
    case 1:
        repair_ultron();
        return 0;
    }
    return 0;
}

char *sub_02a2c0(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a7604);
        return 0;
    }
    return 0;
}

char *sub_02a2f0(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a763c);
        return 0;
    }
    return 0;
}

char *sub_02a320(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a7660);
        return 0;
    }
    return 0;
}

char *sub_02a350(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (orbit_planet == (short)0xAA && (object_is_absent(0x65) && !dat_0b4884 || dat_0b4886))
            return dat_0a76c4;
        return dat_0a7540;
    case 1:
        dat_0b4884 = 1;
        if (!dat_0b4886)
            race_dialog_start(10, 0x52C);
        else
            race_dialog_start(10, 0x532);
        return 0;
    }
    return 0;
}

char *sub_02a3c0(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        race_dialog_start(10, 0x53A);
        return 0;
    }
    return 0;
}

char *artifact_revive(unsigned char mode)
{
    struct ship *s;

    s = fleet_ship_next(0, 0);
    switch (mode) {
    case 0:
        if (fleet_has_ship_type_14())
            return dat_0a76c8;
        return dat_0a76d0;
    case 1:
        dat_0b490a = 1;
        race_dialog_start(10, 0x53B);
        for (; s; s = fleet_ship_next(0, s)) {
            if (s->type == (unsigned char)20) {
                s->state = res_dispatch(20, s->kind);
                return 0;
            }
        }
        return 0;
    }
    return 0;
}

char *sub_02a480(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a76d8);
        return 0;
    }
    return 0;
}

char *sub_02a4b0(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a7740);
        return 0;
    }
    return 0;
}

char *sub_02a4e0(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a778c);
        return 0;
    }
    return 0;
}

char *sub_02a510(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a77d4;
    case 1:
        game_over_screen(dat_0a77f4);
        return 0;
    }
    return 0;
}

char *sub_02a530(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0b48ad ? dat_0a7988 : dat_0a7a04);
        return 0;
    }
    return 0;
}

char *sub_02a570(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (dat_0b48ad && !dat_0b48b4)
            return dat_0a73a8;
        return dat_0a73b4;
    case 1:
        dat_0b48b4 = 1;
        if (!race_test_flag(4, 0x20))
            race_set_flag(4, 0x20, 1);
        text_printf(dat_0a7a50);
        return 0;
    }
    return 0;
}

char *sub_02a5e0(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (dat_0b48b4)
            return dat_0a7a80;
        return dat_0a7a8c;
    case 1:
        dat_0b48b4 = 0;
        text_printf(dat_0a7a98);
        return 0;
    }
    return 0;
}

char *sub_02a620(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        race_dialog_start(10, 0x51A);
        return 0;
    }
    return 0;
}

char *sub_02a650(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (object_is_absent(0x4D) && object_test_flag(0x4D, 0x40))
            return dat_0a7548;
        return dat_0a7558;
    case 1:
        object_mark_used(0x59);
        text_printf(dat_0a7ad4);
        object_set_flag(0x4D, 0x80, 1);
        return 0;
    }
    return 0;
}

char *sub_02a6c0(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a7b8c);
        return 0;
    }
    return 0;
}

char *sub_02a6f0(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a7bd8);
        return 0;
    }
    return 0;
}

void artifact_skim_rainbow_world(void)
{
    struct object_amount *o;

    o = object_get(0x53);
    if (o->amount <= 90)
        o->amount += 10;
    planet_set_flag(orbit_planet, 0x1000, 1);
    text_printf(dat_0a7bec, o->amount);
}

char *sub_02a770(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        race_dialog_start(10, 0x4E2);
        return 0;
    }
    return 0;
}

char *sub_02a7a0(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (planet_test_flag(orbit_planet, 0x200) && !planet_test_flag(orbit_planet, 0x1000)
            && object_is_absent(0x53) && object_is_absent(0x44) && object_is_absent(0x45))
            return dat_0a7cf4;
        return dat_0a7d10;
    case 1:
        artifact_skim_rainbow_world();
        return 0;
    }
    return 0;
}

char *sub_02a820(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        race_dialog_start(10, 0x4E1);
        return 0;
    }
    return 0;
}

char *sub_02a850(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (planet_test_flag(orbit_planet, 0x200) && !planet_test_flag(orbit_planet, 0x1000)
            && object_is_absent(0x53) && object_is_absent(0x44) && object_is_absent(0x45))
            return dat_0a76c4;
        return dat_0a7540;
    case 1:
        artifact_skim_rainbow_world();
        return 0;
    }
    return 0;
}

char *sub_02a8d0(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        race_dialog_start(10, dat_0b4899 ? 0x4BA : 0x4B8);
        return 0;
    }
    return 0;
}

char *sub_02a910(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a7d2c);
        return 0;
    }
    return 0;
}
