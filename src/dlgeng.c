/* Dialog screen, SC3.EXE 0x56330-0x56DEF (see dlgeng.h): text mode, palette,
   starting a race dialog, redraw, portrait, the spoken line. */
#include "dlgeng.h"

char dialog_text_mode_get(void)
{
    return dialog_text_only;
}

void dialog_text_mode_set(char mode)
{
    dialog_text_only = mode;
}

void dialog_palette_save(void)
{
    read_picture_header(0x3200000);
    memcpy(dialog_saved_palette, palette_lut, 0x90);
}

void dialog_palette_restore(void)
{
    if (dialog_picture == 0x3200000)
        memcpy(palette_lut, dialog_saved_palette, 0x90);
    palette_lut[0x2F4] = 0x32;
    palette_lut[0x2F5] = 0x32;
    palette_lut[0x2F6] = 0x32;
    palette_lut[0x2F7] = 0x3F;
    palette_lut[0x2F8] = 0x3F;
    palette_lut[0x2F9] = 0;
    palette_lut[0x2FA] = 0x3F;
    palette_lut[0x2FB] = 0x3F;
    palette_lut[0x2FC] = 0x3F;
    palette_lut[0x2FD] = 0x3F;
    palette_lut[0x2FE] = 0x3F;
    palette_lut[0x2FF] = 0x3F;
}

void dialog_palette_commit(void)
{
    dialog_palette_restore();
    commit_palette();
}

void dialog_run_nested(signed char race, unsigned short node)
{
    dialog_nested = 1;
    dialog_nested_fullscreen = interface_is_mode(3);
    race_dialog_start(race, node);
    if (!dialog_nested_fullscreen)
        interface_leave_fullscreen();
    dialog_nested = 0;
}

void race_dialog_start(signed char race, unsigned short node)
{
    char text_only;
    short slot;

    if (race == (signed char)0x15)
        race = 0x14;
    dialog_fight = 0;
    dialog_game_over = 0;
    dialog_race_char = race;
    slot = dialog_race_slot(race);
    if (slot == -1)
        return;
    if (node == 0xFFFF && race_dialog_table[slot].topic)
        node = race_dialog_table[slot].topic();
    if (node == 0xFFFF)
        return;
    interface_push();
    race_set_flag(dialog_race_char, 1, 1);
    race_set_flag(dialog_race_char, 0x40, 1);
    dat_0b4854 = node;
    if (race == (signed char)11 && node != 0xD2Bu && node != 0xD00u)
        dat_0b4860 = node;
    dialog_portrait_key = choice_get_portrait(node);
    if (dialog_portrait_key == 0)
        dialog_portrait_key = race_get_dialog_node(race);
    text_only = dialog_text_only;
    if (dialog_nested) {
        if (dialog_nested_fullscreen) {
            dialog_text_rect_x1 = 3;
            dialog_text_rect_y1 = 0xB4;
            dialog_text_rect_x2 = 0x255;
            dialog_text_rect_y2 = 0xE7;
            dialog_list_rect[0] = 3;
            dialog_list_rect[1] = 0xB4;
            dialog_list_rect[2] = 0x255;
            dialog_list_rect[3] = 0xE7;
        } else {
            draw_begin();
            interface_enter_fullscreen(0);
            draw_end();
            dialog_text_rect_x1 = 3;
            dialog_text_rect_y1 = 0x78;
            dialog_text_rect_x2 = 0x255;
            dialog_text_rect_y2 = 0x118;
            dialog_list_rect[0] = 3;
            dialog_list_rect[1] = 0x78;
            dialog_list_rect[2] = 0x255;
            dialog_list_rect[3] = 0x118;
        }
        dialog_viewport_x = 0;
        dialog_viewport_y = 0;
        dialog_text_font = 1;
        dialog_picture = 0;
        dialog_text_only = 1;
        dialog_palette_restore();
        set_palette_range(&palette_lut[0x2F4], 0xFC, 0xFF);
        play_sfx(0xF16, 1, 0);
    } else {
        if (race == (signed char)11) {
            dialog_text_rect_x1 = 10;
            dialog_text_rect_y1 = 0x28;
            dialog_text_rect_x2 = 0x190;
            dialog_text_rect_y2 = 0x190;
            dialog_list_rect[0] = 10;
            dialog_list_rect[1] = 0x28;
            dialog_list_rect[2] = 0x190;
            dialog_list_rect[3] = 0x190;
            dialog_viewport_x = 0x1AC;
            dialog_viewport_y = 0x108;
            dialog_text_font = 1;
            dialog_picture = 0x3200001;
            dialog_text_only = 1;
            play_sfx(0xF16, 1, 0);
        } else {
            dialog_text_rect_x1 = 10;
            dialog_text_rect_y1 = 0x172;
            dialog_text_rect_x2 = 0x276;
            dialog_text_rect_y2 = 0x1D6;
            dialog_list_rect[0] = 10;
            dialog_list_rect[1] = 0x172;
            dialog_list_rect[2] = 0x276;
            dialog_list_rect[3] = 0x1D6;
            dialog_viewport_x = 0x64;
            dialog_viewport_y = 0x2F;
            dialog_text_font = 1;
            dialog_picture = 0x3200000;
            if (node >= 0x47Bu && node <= 0x557u)
                play_sfx(0xF15, 1, 0);
            else
                play_sfx(0xF17, 1, 0);
        }
        sub_013cb0();
        dialog_redraw();
        set_viewport(dialog_viewport_x, dialog_viewport_y);
        music_stop(-2);
        if (race_dialog_table[slot].music != -1)
            music_play_with_trigger(race_dialog_table[slot].music, 0);
    }
    if (race_dialog_table[slot].run)
        race_dialog_table[slot].run(node);
    dialog_text_only = text_only;
    set_cursor_arrow();
    race_set_dialog_node(race, dialog_portrait_key);
    set_draw_origin(0, 0);
    if (dialog_game_over) {
        game_over_show(dat_0b4856);
    } else if (dialog_fight && encounter_is_active()) {
        if (!encounter_run_melee(0, encounter_get_fleet())) {
            game_over_show(6);
        } else if (!encounter_get_flag()) {
            if (dat_0b4881)
                dat_0b4881 = 0;
            else
                event_battle_challenge(race);
        }
    }
    encounter_clear();
    restore_loaded_view();
    interface_pop();
}

void dialog_redraw(void)
{
    if (!dialog_nested) {
        draw_begin();
        set_draw_origin(0, 0);
        draw_sprite(get_cached_picture(dialog_picture, 1));
        dialog_draw_portrait(dialog_portrait_index(dialog_race_char, dialog_portrait_key));
        clear_palette();
        draw_end();
        dialog_palette_restore();
        commit_palette();
    }
}

void dialog_draw_portrait(short portrait)
{
    int picture;

    if (!dialog_nested && portrait != -1) {
        picture = dialog_portrait_table[portrait].picture;
        if (picture != -1) {
            if (dialog_portrait_table[portrait].race == (signed char)11)
                set_draw_origin(0, 0);
            else
                set_draw_origin(dialog_viewport_x, dialog_viewport_y);
            read_picture_header(picture);
            draw_sprite(get_cached_picture(picture, 1));
        }
    }
}

void dialog_say_line(unsigned short node)
{
    struct sprite save;
    struct ui_event ev;
    int ctx;
    char waiting;
    short portrait;
    short clip;
    short voice;
    int text;
    int h;
    int start;

    save = sprite_init();
    if (!choice_is_selected(node, 0))
        return;
    set_cursor_shape3();
    if (dialog_is_interactive() && dialog_clip_enabled) {
        portrait = choice_get_portrait(node);
        if (portrait != 0 && portrait != dialog_portrait_key) {
            clip = dialog_clip_find(dialog_race_char, dialog_portrait_key, portrait, 0, 1);
            if (clip != -1) {
                set_viewport(dialog_viewport_x, dialog_viewport_y);
                dialog_clip_play(dialog_clip_table[clip].clip);
            }
            dialog_draw_portrait(dialog_portrait_index(dialog_race_char, portrait));
            dialog_palette_commit();
            dialog_portrait_key = portrait;
        }
    }
    text = choice_get_text_id(node);
    if (!voice_enabled() || dialog_text_only) {
        ctx = push_text_context(dialog_text_rect_x1, dialog_text_rect_y1, dialog_text_rect_x2, dialog_text_rect_y2);
        draw_begin();
        set_draw_origin(0, 0);
        capture_rect(&save, dialog_text_rect_x1, dialog_text_rect_y1, dialog_text_rect_x2, dialog_text_rect_y2);
        text_context_select(ctx);
        if (choice_text_is_quoted(node))
            set_text_context(ctx, dialog_text_font, 0xFF, -1);
        else
            set_text_context(ctx, dialog_text_font, 0xFE, -1);
        text_context_set_indent(ctx, cursor_half_w, cursor_half_h);
        text_printf(text);
        pop_text_context(ctx);
        draw_end();
    }
    voice = dialog_voice_id(node, 0);
    if (voice_enabled() && dialog_voice_enabled && voice > -1 && voice_record_field(voice) > 0) {
        if (!poll_event()) {
            if (dialog_is_interactive() && dialog_clip_enabled) {
                h = voice_play(voice);
                clip = dialog_clip_find(dialog_race_char, dialog_portrait_key, dialog_portrait_key, 1, 0);
                set_viewport(dialog_viewport_x, dialog_viewport_y);
                if (clip != -1)
                    dialog_clip_open(dialog_clip_table[clip].clip);
                do {
                    if (clip == -1 || !dialog_clip_frame()) {
                        clip = dialog_clip_find(dialog_race_char, dialog_portrait_key, dialog_portrait_key, 1, 0);
                        if (clip != -1) {
                            dialog_clip_open(dialog_clip_table[clip].clip);
                            dialog_clip_frame();
                        }
                    }
                } while (voice_stream_refill(h) && (AIL_sample_status(h) & 4) && !poll_event());
                dialog_draw_portrait(dialog_portrait_index(dialog_race_char, dialog_portrait_key));
                voice_stop(h);
                dialog_clip_close();
            } else {
                voice_play_blocking(voice, 0);
            }
        }
    } else {
        set_timer(strlen((char *)text_get(text)) * 45 + 2500);
        if (dialog_is_interactive() && dialog_clip_enabled) {
            waiting = 1;
            start = get_ticks();
            do {
                ui_get_event(0xF, &ev);
                switch (ev.type) {
                case 1:
                case 4:
                    waiting = 0;
                    continue;
                }
                if (get_ticks() - start > 2500) {
                    clip = dialog_clip_find(dialog_race_char, dialog_portrait_key, dialog_portrait_key, 0, 0);
                    if (clip == -1) {
                        waiting = 0;
                    } else {
                        set_viewport(dialog_viewport_x, dialog_viewport_y);
                        if (!dialog_clip_play(dialog_clip_table[clip].clip))
                            waiting = 0;
                        else if (*text_get(text) == 0)
                            waiting = 0;
                        dialog_draw_portrait(dialog_portrait_index(dialog_race_char, dialog_portrait_key));
                        start = get_ticks();
                    }
                }
            } while (waiting);
        }
        while (!timer_expired() && !poll_event())
            ;
    }
    poll_input_event();
    mouse_wait_release();
    if (save.used) {
        set_draw_origin(0, 0);
        draw_sprite(&save);
        sprite_free(&save);
    }
    set_cursor_arrow();
}
