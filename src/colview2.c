/* The colony view, SC3.EXE 0x18950-0x191FF: redrawing it, the bars and pictures, the facility
   icons by race kind and level (two jump tables follow colony_toggle_redraw and
   colony_select_facility), opening and closing the view. */
#include "colview.h"

void colony_view_redraw(void)
{
    unsigned k;
    struct slider *w;
    int i;

    if (colony_view_colony->level[11])
        widget2_set_picture(4, res_value(colony_view_colony->ship_race));
    else
        widget2_set_picture(4, res_value(colony_view_colony->ship_race) + 2);
    draw_sprite(get_cached_picture(orbit_planet % 21 + 0x2CB0000, 1));
    draw_sprite(get_cached_picture(0xDC001F, 1));
    colony_draw_efficiency_panel();
    set_draw_origin(0x14, 0x14);
    for (k = 0; k < 12; k++)
        draw_sprite(&colony_icon_sprites[k]);
    for (i = 0; i < 7; i++) {
        w = slider_ptr(i);
        sub_015170(w->x1 - 15, w->x2 + 15, w->y - 15, w->y + 15, 3, 7);
        sub_015210(w->x1 - 15, w->x2 + 15, w->y - 15, w->y + 15, 10, 1);
        load_font(2);
        set_text_pos(w->x1 - 8, w->y - 10);
        set_text_colors(0xF, -1);
        set_text_outline_color(-1);
        draw_text(w->label);
    }
    colony_update_facility_numbers(1);
    colony_draw_object_counts();
    colony_update_sliders();
}

void colony_update_sliders(void)
{
    int cost;
    int v;

    cost = build_action_cost(0, colony_view_colony->level[0]);
    cost = cost < 1 ? 1 : cost;
    v = colony_view_colony->pop * 100 / cost;
    bar_set_value(0, v < 1 ? 1 : v);
    build_action_cost(4, colony_view_colony->level[4]);
    v = colony_view_colony->raw / 1000;
    if (v < 1)
        v = 1;
    bar_set_value(1, v);
    cost = build_action_cost(7, colony_view_colony->level[7]) / 100;
    cost = cost < 1 ? 1 : cost;
    v = colony_view_colony->material / cost;
    if (v < 1)
        v = 1;
    bar_set_value(2, v);
    bar_set_value(3, colony_view_colony->progress_build / 1000);
    bar_set_value(4, colony_view_colony->progress_ship / 1000);
    bar_set_value(5, colony_view_colony->progress_store / 1000);
    set_draw_origin(0, 0);
    if (colony_view_colony->stored_object == (signed char)-1)
        widget2_set_picture(5, colony_store_none_pics[race_get_kind(colony_view_colony->race)]);
    gui_draw_all();
    colony_draw_counters();
}

void colony_toggle_redraw(void)
{
    if (colony_view_dirty) {
        colony_view_dirty = 0;
        colony_view_redraw();
    } else
        colony_update_sliders();
}

void colony_update_facility_icon(int i, unsigned char anim)
{
    if (i == 2) {
        sprite_free(&colony_icon_sprites[i]);
        load_sprite(&colony_icon_sprites[i], colony_facilities[i].pic + 1);
    } else if (colony_view_colony->level[i] != 0 || anim) {
        sprite_free(&colony_icon_sprites[i]);
        load_sprite(&colony_icon_sprites[i],
                    anim + (colony_view_colony->level[i] * 2 + colony_facilities[i].pic - 1));
    } else {
        switch (i) {
        case 3:
        case 6:
        case 9:
        case 11:
            sprite_free(&colony_icon_sprites[i]);
            load_sprite(&colony_icon_sprites[i], colony_facilities[i].pic);
            break;
        }
    }
    colony_icon_sprites[i].f1d = 4;
}

void colony_update_facility_slider(int i)
{
    widget3_set_flags(colony_facility_sliders[i], 0x80,
                      colony_view_colony->level[i] > 0 && (i != 2 || colony_view_colony->building != -1));
}

void colony_select_facility(unsigned i)
{
    if (i != colony_view_colony->building) {
        colony_update_facility_icon(i, 0);
        switch (i) {
        case 11:
            colony_update_facility_icon(10, 0);
            break;
        case 2:
            colony_update_facility_icon(1, 0);
            break;
        }
    }
    switch ((unsigned char)colony_view_colony->building) {
    case 2:
        colony_update_facility_icon(2, 0);
        colony_update_facility_icon(1, 1);
        break;
    case 11:
        colony_update_facility_icon(11, 1);
        colony_update_facility_icon(10, 1);
        break;
    case 0xFF:
        break;
    default:
        colony_update_facility_icon(colony_view_colony->building, 1);
        break;
    }
    colony_view_dirty = 1;
}

void colony_load_facility_icons(void)
{
    unsigned k;
    int i;

    switch (race_get_kind(colony_view_colony->race)) {
    case 0:
        for (k = 0; k < 12; k++)
            colony_facilities[k] = facilities_kind0[k];
        break;
    case 1:
        for (k = 0; k < 12; k++)
            colony_facilities[k] = facilities_kind1[k];
        break;
    case 2:
        for (k = 0; k < 12; k++)
            colony_facilities[k] = facilities_kind2[k];
        break;
    case 3:
        for (k = 0; k < 12; k++)
            colony_facilities[k] = facilities_kind3[k];
        break;
    }
    for (i = 0; i < 12; i++) {
        colony_icon_sprites[i] = sprite_init();
        if (i != colony_view_colony->building)
            colony_update_facility_icon(i, 0);
    }
    colony_select_facility(colony_view_colony->building);
    if (colony_view_colony->building != -1)
        widget2_set_picture(3, colony_facilities[colony_view_colony->building].pic2);
    else
        widget2_set_picture(3, colony_build_none_pics[race_get_kind(colony_view_colony->race)]);
}

void colony_view_open(void)
{
    unsigned k;
    int i;

    for (k = 0; k < 7; k++)
        colony_number_saves[k] = sprite_init();
    widget1_add_n(dat_0b09bc, 5);
    widget1_set_flags(0, 2, !system_is_navigable());
    widget3_add_n(dat_0b0c60, 7);
    for (i = 0; i < 7; i++) {
        slider_set_value(i, colony_view_colony->prio[colony_slider_actions[i]]);
        widget3_set_flags(i, 0x80, colony_view_colony->level[colony_slider_actions[i]] > 0
                                       && (i != 0 || colony_view_colony->building != -1));
    }
    widget4_add_n(dat_0b0b64, 6);
    widget2_add_n(dat_0b0a54, 6);
    widget2_add_n(dat_0b0b08, 3);
    widget2_set_picture(0, object_value_by_compact(colony_view_colony->race));
    widget2_set_picture(1, 0xDC001B);
    widget2_set_picture(2, 0xC80022);
    if (colony_view_colony->level[11])
        widget2_set_picture(4, res_value(colony_view_colony->ship_race));
    else
        widget2_set_picture(4, res_value(colony_view_colony->ship_race) + 2);
    if (colony_view_colony->stored_object == (signed char)-1)
        widget2_set_picture(5, colony_store_none_pics[race_get_kind(colony_view_colony->race)]);
    else
        widget2_set_picture(5, object_value(colony_view_colony->stored_object));
    colony_load_facility_icons();
    read_picture_header(orbit_planet % 21 + 0x2CB0015);
    sub_015040(0xFF, 0xFF);
    colony_view_redraw();
}

void colony_view_close(void)
{
    unsigned k;

    gui_shutdown();
    for (k = 0; k < 12; k++)
        sprite_free(&colony_icon_sprites[k]);
    for (k = 0; k < 7; k++)
        sprite_free(&colony_number_saves[k]);
}
