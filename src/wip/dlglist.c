/* Draft of ui_choice_list_screen (SC3.EXE 0x56DF0, see dlgeng.h): the list of
   answers. 9 of 848 instructions differ (regions.py; 26 before 24.11), the frame and every
   stack slot match. Found 24.11 with regions.py --variants and search.py --climb --regions:
   - the two "last row" tests are written differently in the original: one compares
     last_visible == count - 1, the other last_visible == over - 1 (the same value after
     over == count; the register choice and the xor eax,ecx trick follow the form);
   - dialog_choice_last_visible = dialog_choice_scroll = ... (scroll is stored first);
   - mark is set before r.y in the scroll branch; top - (cursor_h + cursor_h / 2) at the
     first scroll marker;
   - if (clicked) break; before the hit != over test (the original jumps straight out of
     the loop);
   - mark declared before dy (the spill of dy + bottom in the scroll loop needs it).
   Left: the original loads dat_0aaf6c into ebx before "if (hit == dialog_choice_count)" in
   the first "more below" marker (a variable set before the test: mark or a block local),
   and loads cursor_h once at the first scroll marker. Any such variable moves the
   registers of the whole function (69-74 instructions differ; declaration climbing gets 39),
   so something else differs with it. */
#include "../dlgeng.h"

unsigned short ui_choice_list_screen(unsigned short list)
{
    struct sprite save;
    struct ui_event ev;
    int y2;
    int ctx;
    int x1;
    unsigned short over;
    struct point r;
    int i;
    int h;
    int x2;
    int y1;
    struct point q;
    int start;
    struct point p;
    short clip;
    short clicked;
    unsigned short hit;
    unsigned char *mark;
    int dy;

    save = sprite_init();
    ctx = push_text_context(dialog_list_rect[0], dialog_list_rect[1], dialog_list_rect[2], dialog_list_rect[3]);
    x1 = dialog_list_rect[0];
    y1 = dialog_list_rect[1] - cursor_h - cursor_h / 2;
    x2 = dialog_list_rect[2];
    y2 = dialog_list_rect[3];
    y2 += cursor_h;
    text_context_select(ctx);
    set_text_context(ctx, dialog_text_font, 0xFE, -1);
    set_draw_origin(0, 0);
    capture_rect(&save, x1, y1, x2, y2);
    dialog_choice_count = 0;
    p.x = 0;
    p.y = 0;
    dialog_choice_scroll = 0;
    dialog_choice_last_visible = 0;
    for (i = 0; i < choice_count(list); i++) {
        if (choice_is_selected(list, i)) {
            dialog_choice_rows[dialog_choice_count].item = i;
            dialog_choice_rows[dialog_choice_count].top = p.y;
            dialog_choice_rows[dialog_choice_count].text = choice_get_text(list, i);
            p.x = 0;
            p.y = dialog_choice_rows[dialog_choice_count].bottom
                = text_wrap_height(dialog_choice_rows[dialog_choice_count].text, dialog_list_rect[0], p.y,
                                   dialog_list_rect[2]);
            q = p;
            dialog_text_to_screen_pos(ctx, &q);
            if (q.y < dialog_list_rect[3])
                dialog_choice_last_visible = dialog_choice_count;
            if (++dialog_choice_count == 16)
                break;
        }
    }
    if (dialog_choice_count == 0)
        goto none;
    mouse_get_state(&q.x, &q.y);
    p = q;
    dialog_screen_to_text_pos(ctx, &p);
    hit = dialog_list_hit_test(p);
    if (hit == 0xFFFF && dialog_choice_scroll == 0)
        hit = 0;
    else if (hit == dialog_choice_count && dialog_choice_last_visible == dialog_choice_count - 1)
        hit = dialog_choice_count - 1;
    over = hit;
    for (i = 0; i < dialog_choice_count; i++) {
        if (i == hit)
            set_text_context(ctx, dialog_text_font, 0xFD, -1);
        else if (choice_is_asked(list, dialog_choice_rows[i].item) && list != 0x8595u)
            set_text_context(ctx, dialog_text_font, 0xFC, -1);
        else
            set_text_context(ctx, dialog_text_font, 0xFE, -1);
        p.x = 0;
        p.y = dialog_choice_rows[i].bottom;
        q = p;
        dialog_text_to_screen_pos(ctx, &q);
        if (q.y < dialog_list_rect[3]) {
            p.x = 0;
            p.y = dialog_choice_rows[i].top;
            text_context_set_indent(ctx, cursor_half_w, p.y);
            text_printf((int)dialog_choice_rows[i].text);
        }
    }
    if (dialog_choice_last_visible != dialog_choice_count - 1) {
        p.x = cursor_half_w;
        p.y = dialog_choice_rows[dialog_choice_last_visible].bottom;
        q = p;
        dialog_text_to_screen_pos(ctx, &q);
        set_text_pos(q.x, q.y);
        if (hit == dialog_choice_count)
            set_text_colors(0xFD, -1);
        else
            set_text_colors(0xFE, -1);
        draw_begin();
        draw_text(dat_0aaf6c);
        draw_end();
    }
    set_viewport(dialog_viewport_x, dialog_viewport_y);
    clip = -1;
    start = get_ticks();
    do {
        if (clip == -1) {
            if (get_ticks() - start > 2500) {
                clip = dialog_clip_find(dialog_race_char, dialog_portrait_key, dialog_portrait_key, 0, 0);
                if (clip != -1) {
                    dialog_clip_open(dialog_clip_table[clip].clip);
                    dialog_clip_frame();
                }
            }
        } else if (!dialog_clip_frame()) {
            dialog_draw_portrait(dialog_portrait_index(dialog_race_char, dialog_portrait_key));
            clip = -1;
            start = get_ticks();
        }
        ui_get_event(0xF, &ev);
        clicked = 0;
        switch (ev.type) {
        case 1:
            if (ev.key == (short)0x1FF)
                save_screenshot_pcx();
            break;
        case 4:
            if (hit == 0xFFFF && dialog_choice_scroll != 0
                || hit == dialog_choice_count && dialog_choice_last_visible != dialog_choice_count - 1) {
                dy = 0;
                if (hit == 0xFFFF) {
                    for (i = dialog_choice_scroll - 1; i >= 0; i--) {
                        h = dialog_list_rect[3] - dialog_list_rect[1];
                        if (dy + dialog_choice_rows[i].bottom - dialog_choice_rows[i].top >= h)
                            break;
                        dy += dialog_choice_rows[i].bottom - dialog_choice_rows[i].top;
                    }
                    i++;
                    dialog_choice_scroll = i;
                    dialog_choice_last_visible = i;
                } else {
                    dy = dialog_choice_rows[dialog_choice_scroll].top
                        - dialog_choice_rows[dialog_choice_last_visible].bottom;
                    dialog_choice_last_visible = dialog_choice_scroll = dialog_choice_last_visible + 1;
                }
                for (i = 0; i < dialog_choice_count; i++) {
                    dialog_choice_rows[i].top += dy;
                    dialog_choice_rows[i].bottom += dy;
                    if (dialog_choice_rows[i].top >= 0
                        && dialog_choice_rows[i].bottom < dialog_list_rect[3] - dialog_list_rect[1])
                        dialog_choice_last_visible = i;
                }
                set_draw_origin(0, 0);
                draw_sprite(&save);
                q.x = ev.pos.x;
                q.y = ev.pos.y;
                p = q;
                dialog_screen_to_text_pos(ctx, &p);
                hit = dialog_list_hit_test(p);
                if (hit == 0xFFFF && dialog_choice_scroll == 0)
                    hit = 0;
                else if (over == dialog_choice_count && dialog_choice_last_visible == dialog_choice_count - 1)
                    hit = dialog_choice_count - 1;
                over = hit;
                for (i = 0; i < dialog_choice_count; i++) {
                    if (i == hit)
                        set_text_context(ctx, dialog_text_font, 0xFD, -1);
                    else if (choice_is_asked(list, dialog_choice_rows[i].item) && list != 0x8595u)
                        set_text_context(ctx, dialog_text_font, 0xFC, -1);
                    else
                        set_text_context(ctx, dialog_text_font, 0xFE, -1);
                    if (dialog_choice_rows[i].top >= 0
                        && dialog_choice_rows[i].bottom < dialog_list_rect[3] - dialog_list_rect[1]) {
                        p.x = 0;
                        p.y = dialog_choice_rows[i].top;
                        text_context_set_indent(ctx, cursor_half_w, p.y);
                        text_printf((int)dialog_choice_rows[i].text);
                    }
                }
                if (dialog_choice_scroll != 0) {
                    p.x = cursor_half_w;
                    p.y = dialog_choice_rows[dialog_choice_scroll].top - (cursor_h + cursor_h / 2);
                    q = p;
                    dialog_text_to_screen_pos(ctx, &q);
                    set_text_pos(q.x, q.y);
                    if (hit == 0xFFFF)
                        set_text_colors(0xFD, -1);
                    else
                        set_text_colors(0xFE, -1);
                    draw_begin();
                    draw_text(dat_0aaf78);
                    draw_end();
                }
                if (dialog_choice_last_visible != dialog_choice_count - 1) {
                    p.x = cursor_half_w;
                    p.y = dialog_choice_rows[dialog_choice_last_visible].bottom;
                    q = p;
                    dialog_text_to_screen_pos(ctx, &q);
                    set_text_pos(q.x, q.y);
                    if (hit == dialog_choice_count)
                        set_text_colors(0xFD, -1);
                    else
                        set_text_colors(0xFE, -1);
                    draw_begin();
                    draw_text(dat_0aaf6c);
                    draw_end();
                }
            } else {
                clicked = ev.key;
            }
            break;
        case 2:
            q.x = ev.pos.x;
            q.y = ev.pos.y;
            p = q;
            dialog_screen_to_text_pos(ctx, &p);
            over = dialog_list_hit_test(p);
            if (over == 0xFFFF && dialog_choice_scroll == 0)
                over = 0;
            else if (over == dialog_choice_count && dialog_choice_last_visible == over - 1)
                over = dialog_choice_count - 1;
            break;
        }
        if (clicked != 0)
            break;
        if (hit != over) {
            if (hit == 0xFFFF || hit == dialog_choice_count) {
                if (hit == 0xFFFF && dialog_choice_scroll != 0) {
                    r.x = cursor_half_w;
                    r.y = dialog_choice_rows[dialog_choice_scroll].top - cursor_h - cursor_h / 2;
                    dialog_text_to_screen_pos(ctx, &r);
                    set_text_pos(r.x, r.y);
                    set_text_colors(0xFE, -1);
                    draw_begin();
                    draw_text(dat_0aaf78);
                    draw_end();
                } else {
                    r.x = cursor_half_w;
                    r.y = dialog_choice_rows[dialog_choice_last_visible].bottom;
                    dialog_text_to_screen_pos(ctx, &r);
                    set_text_pos(r.x, r.y);
                    set_text_colors(0xFE, -1);
                    draw_begin();
                    draw_text(dat_0aaf6c);
                    draw_end();
                }
            } else {
                r.x = 0;
                r.y = dialog_choice_rows[hit].top;
                q = r;
                dialog_text_to_screen_pos(ctx, &q);
                if (dialog_choice_rows[hit].top >= 0
                    && dialog_choice_rows[hit].bottom < dialog_list_rect[3] - dialog_list_rect[1]) {
                    if (choice_is_asked(list, dialog_choice_rows[hit].item) && list != 0x8595u)
                        set_text_context(ctx, dialog_text_font, 0xFC, -1);
                    else
                        set_text_context(ctx, dialog_text_font, 0xFE, -1);
                    text_context_set_indent(ctx, cursor_half_w, r.y);
                    text_printf((int)dialog_choice_rows[hit].text);
                }
            }
            hit = over;
            if (hit == 0xFFFF || hit == dialog_choice_count) {
                r.x = cursor_half_w;
                if (hit == 0xFFFF) {
                    mark = dat_0aaf78;
                    r.y = dialog_choice_rows[dialog_choice_scroll].top - cursor_h - cursor_h / 2;
                } else {
                    r.y = dialog_choice_rows[dialog_choice_last_visible].bottom;
                    mark = dat_0aaf6c;
                }
                dialog_text_to_screen_pos(ctx, &r);
                set_text_pos(r.x, r.y);
                set_text_colors(0xFD, -1);
                draw_begin();
                draw_text(mark);
                draw_end();
            } else {
                r.x = 0;
                r.y = dialog_choice_rows[hit].top;
                q = r;
                dialog_text_to_screen_pos(ctx, &q);
                if (dialog_choice_rows[hit].top >= 0
                    && dialog_choice_rows[hit].bottom < dialog_list_rect[3] - dialog_list_rect[1]) {
                    choice_get_text(list, dialog_choice_rows[hit].item);
                    set_text_context(ctx, dialog_text_font, 0xFD, -1);
                    text_context_set_indent(ctx, cursor_half_w, r.y);
                    text_printf((int)dialog_choice_rows[hit].text);
                }
            }
        }
    } while (clicked == 0);
    dialog_draw_portrait(dialog_portrait_index(dialog_race_char, dialog_portrait_key));
    dialog_clip_close();
    poll_input_event();
    mouse_wait_release();
    set_draw_origin(0, 0);
    draw_sprite(&save);
    sprite_free(&save);
    pop_text_context(ctx);
    return dialog_choice_rows[hit].item;
none:
    set_draw_origin(0, 0);
    draw_sprite(&save);
    sprite_free(&save);
    pop_text_context(ctx);
    return 0xFFFF;
}
