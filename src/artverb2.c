/* SC3.EXE 0x2AA60-0x2B52F: sub_02aa60, ultron_repair, sub_02abd0, sub_02ac00, sub_02ac30,
   sub_02ac70, sub_02aca0, sub_02ace0, sub_02ad10, sub_02ad40, sub_02ae20, sub_02ae50,
   artifact_jettison, sub_02af20, artifact_power_toggle, sub_02b030, artifact_launch_larvacide,
   sub_02b0c0, artifact_use_serum, sub_02b190, sub_02b1e0, artifact_transport_ortog, sub_02b290,
   sub_02b2e0, artifact_transport_to_surface, sub_02b360, artifact_discharge_sentience,
   artifact_examine_effects, artifact_research_at_colony. */
#include "artverb.h"

char *sub_02aa60(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        if (!object_test_flag(0x4D, 0x40)) {
            text_printf(dat_0a7ebc);
            return 0;
        }
        if (!object_test_flag(0x4D, 0x80)) {
            race_dialog_start(10, 0x4CE);
            return 0;
        }
        text_printf(dat_0a7ed8);
        return 0;
    }
    return 0;
}

char *ultron_repair(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (object_is_absent(0x60) && object_is_absent(0x61) && object_is_absent(0x62)
            || object_is_absent(0x59) && object_test_flag(0x4D, 0x40))
            return dat_0a7f0c;
        return dat_0a7f10;
    case 1:
        if (object_is_absent(0x60) && object_is_absent(0x61) && object_is_absent(0x62)) {
            object_mark_used(0x60);
            object_mark_used(0x61);
            object_mark_used(0x62);
            text_printf(dat_0a7f18);
            object_set_flag(0x4D, 0x40, 1);
        } else {
            object_mark_used(0x59);
            text_printf(dat_0a7ffc);
            object_set_flag(0x4D, 0x80, 1);
        }
        return 0;
    }
    return 0;
}

char *sub_02abd0(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a80ac);
        return 0;
    }
    return 0;
}

void sub_02ac00(void)
{
    object_mark_used(0x4F);
    object_mark_used(0x4E);
    object_consume(0x50);
    race_dialog_start(10, 0x517);
}

char *sub_02ac30(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (object_is_absent(0x4F) && dat_0b48e1)
            return dat_0a8100;
        return dat_0a7540;
    case 1:
        sub_02ac00();
        return 0;
    }
    return 0;
}

char *sub_02ac70(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a8120);
        return 0;
    }
    return 0;
}

char *sub_02aca0(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (object_is_absent(0x4E) && dat_0b48e1)
            return dat_0a8174;
        return dat_0a7540;
    case 1:
        sub_02ac00();
        return 0;
    }
    return 0;
}

char *sub_02ace0(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a818c);
        return 0;
    }
    return 0;
}

char *sub_02ad10(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        race_dialog_start(10, 0x4DF);
        return 0;
    }
    return 0;
}

char *sub_02ad40(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (object_is_absent(0x5F) && planet_test_flag(orbit_planet, 0x800))
            return dat_0a76c4;
        return dat_0a7540;
    case 1:
        race_dialog_start(10, 0x4E0);
        dat_0b48d0 = 1;
        planet_set_flag(orbit_planet, 0x800, 0);
        fleet_add_ship(fleet_get_or_create(orbit_planet, 0), 0x1C, -1);
        colony_reset_priority(orbit_planet, 1);
        if (sub_011fb0()) {
            race_set_class(8, 0);
            object_mark_used(0x51);
            object_mark_used(0x56);
            object_mark_used(0x52);
            object_mark_used(0x5F);
        }
        return 0;
    }
    return 0;
}

char *sub_02ae20(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a81f8);
        return 0;
    }
    return 0;
}

char *sub_02ae50(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        race_dialog_start(10, 0x4E3);
        return 0;
    }
    return 0;
}

char *artifact_jettison(unsigned char mode)
{
    struct object_amount *o;

    switch (mode) {
    case 0:
        o = object_get(0x53);
        if (o && o->amount >= 100 && orbit_planet == (short)0x3F5)
            return dat_0a8248;
        return dat_0a8254;
    case 1:
        object_mark_used(0x53);
        interface_push();
        encounter_start_dialog(1);
        if (interface_is_running()) {
            sub_013cb0();
            set_viewport(0, 0x50);
            show_message_by_id(0x399);
            show_message_by_id(0x39A);
            sub_013cf0();
            queue_schedule_event(sub_012960, 5);
        }
        interface_pop();
        return 0;
    }
    return 0;
}

char *sub_02af20(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        race_dialog_start(10, 0x4AB);
        return 0;
    }
    return 0;
}

char *artifact_power_toggle(unsigned char mode)
{
    struct colony *c;
    short n;

    switch (mode) {
    case 0:
        if (object_test_flag(0x54, 0x40))
            return dat_0a8260;
        return dat_0a826c;
    case 1:
        if (object_test_flag(0x54, 0x40)) {
            object_set_flag(0x54, 0x40, 0);
            race_dialog_start(10, 0x4AE);
            return 0;
        }
        object_set_flag(0x54, 0x40, 1);
        if (!dat_0b489a) {
            for (n = 0; n < (short)0x404; n++) {
                c = colony_find(n);
                if (c && planet_get_system(c->planet) == current_system && c->side == (char)1) {
                    race_dialog_start(10, 0x4B0);
                    return 0;
                }
            }
        }
        race_dialog_start(10, 0x4AD);
        return 0;
    }
    return 0;
}

char *sub_02b030(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a8274);
        return 0;
    }
    return 0;
}

char *artifact_launch_larvacide(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (orbit_planet == (short)0x86)
            return dat_0a82c8;
        return dat_0a82d0;
    case 1:
        object_mark_used(0x55);
        text_printf(dat_0a82d8);
        sub_015fd0(0);
        race_dialog_start(13, 0x5F8);
        return 0;
    }
    return 0;
}

char *sub_02b0c0(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a83c8);
        return 0;
    }
    return 0;
}

char *artifact_use_serum(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (planet_test_flag(orbit_planet, 0x800))
            return dat_0a76c4;
        return dat_0a7540;
    case 1:
        race_dialog_start(10, 0x4DE);
        planet_set_flag(orbit_planet, 0x800, 0);
        race_set_class(8, sub_011fb0() ? 0 : 1);
        colony_reset_priority(orbit_planet, 0);
        queue_schedule_event(sub_012360, 1);
        return 0;
    }
    return 0;
}

char *sub_02b190(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        race_dialog_start(10, object_test_flag(0x5A, 0x40) ? 0x543 : 0x542);
        return 0;
    }
    return 0;
}

char *sub_02b1e0(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a842c);
        return 0;
    }
    return 0;
}

char *artifact_transport_ortog(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (dat_0b4884 && orbit_planet == (short)0xAA && object_is_absent(0x65))
            return dat_0a8444;
        if (dat_0b4883)
            return dat_0a8458;
        return dat_0a846c;
    case 1:
        object_mark_used(0x65);
        text_printf(dat_0a8478);
        dat_0b4886 = 1;
        race_dialog_start(16, 0x6D7);
        return 0;
    }
    return 0;
}

char *sub_02b290(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        race_dialog_start(10, object_test_flag(0x57, 0x40) ? 0x4BD : 0x4BB);
        return 0;
    }
    return 0;
}

char *sub_02b2e0(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        race_dialog_start(10, 0x4FE);
        return 0;
    }
    return 0;
}

char *artifact_transport_to_surface(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (orbit_planet == (short)0x5C && dat_0b48c8)
            return dat_0a84d8;
        return dat_0a846c;
    case 1:
        object_mark_used(0x4C);
        queue_schedule_event(sub_0122d0, 1);
        return 0;
    }
    return 0;
}

char *sub_02b360(unsigned char mode)
{
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        text_printf(dat_0a84f0);
        return 0;
    }
    return 0;
}

char *artifact_discharge_sentience(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (orbit_planet == (short)0x403 && race_met_enough())
            return dat_0a85c8;
        return dat_0a85dc;
    case 1:
        text_printf(dat_0a85e8);
        queue_cancel_event(sub_012cd0);
        sub_012cd0();
        return 0;
    }
    return 0;
}

char *artifact_examine_effects(unsigned char mode)
{
    int i, found;

    found = -1;
    switch (mode) {
    case 0:
        return dat_0a7118;
    case 1:
        if (!object_test_flag(menu_object, 0x20)) {
            text_printf(dat_0a863c);
            return 0;
        }
        for (i = 0; 20 > i; i++) {
            if (menu_object == dat_0b5a18[i].object) {
                found = i;
                break;
            }
        }
        if (found == -1 || !race_test_flag(dat_0b5a18[i].race, 1)) {
            text_printf(dat_0a8670);
            return 0;
        }
        sprintf(dat_0e5750, dat_0a869c, dat_0b35cc[dat_0b5a18[found].race], dat_0b5a18[found].value);
        text_printf(dat_0e5750);
        return 0;
    }
    return 0;
}

char *artifact_research_at_colony(unsigned char mode)
{
    switch (mode) {
    case 0:
        if (colony_can_host_object(orbit_planet) && !object_test_flag(menu_object, 0x20))
            return dat_0a86e4;
        return dat_0a86f0;
    case 1:
        text_printf(dat_0a86fc);
        object_assign_to_planet(orbit_planet, menu_object);
        return 0;
    }
    return 0;
}
