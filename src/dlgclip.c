/* Dialog screen, SC3.EXE 0x57B20-0x57FEF (see dlgeng.h): text/screen positions,
   hit test of the answer list, race and portrait lookups, ending, clips. */
#include "dlgeng.h"

void dialog_screen_to_text_pos(int ctx, struct point *p)
{
    int x, y;

    text_context_get_origin(ctx, &x, &y);
    p->x -= x;
    p->y -= y;
}

void dialog_text_to_screen_pos(int ctx, struct point *p)
{
    int x, y;

    text_context_get_origin(ctx, &x, &y);
    p->x += x;
    p->y += y;
}

unsigned short dialog_list_hit_test(struct point p)
{
    unsigned short hit = 0xFFFF;
    int i;

    if (p.y < dialog_choice_rows[dialog_choice_scroll].top || dialog_choice_count == 0) {
        hit = 0xFFFF;
    } else if (p.y >= dialog_choice_rows[dialog_choice_last_visible].bottom) {
        hit = dialog_choice_count;
    } else {
        for (i = 0; i < dialog_choice_count; i++) {
            if ((int)p.y >= (int)dialog_choice_rows[i].top && (int)p.y < (int)dialog_choice_rows[i].bottom) {
                hit = i;
                break;
            }
        }
    }
    return hit;
}

char dialog_race_has_no_class(void)
{
    return race_get_class(dialog_race_char) == 0;
}

void dialog_race_clear_class(void)
{
    race_set_class(dialog_race_char, 0);
}

short dialog_voice_id(unsigned short node, unsigned short n)
{
    short slot;

    slot = dialog_race_slot(dialog_race_char);
    if (race_dialog_table[slot].voice)
        return race_dialog_table[slot].voice(node, n);
    if (choice_node_exists(node))
        return choice_is_valid(node, n);
    return -1;
}

short dialog_race_slot(signed char race)
{
    short i;

    for (i = 0; i < sizeof race_dialog_table / sizeof race_dialog_table[0]; i++) {
        if (race == race_dialog_table[i].race)
            return i;
    }
    return -1;
}

short dialog_portrait_index(signed char race, short key)
{
    short i;

    for (i = 0; i < sizeof dialog_portrait_table / sizeof dialog_portrait_table[0]; i++) {
        if (race == dialog_portrait_table[i].race && key == dialog_portrait_table[i].key)
            return i;
    }
    return -1;
}

short dialog_clip_find(signed char race, short from, short to, short kind, char random)
{
    short i;
    short sum = 0;

    for (i = 0; i < sizeof dialog_clip_table / sizeof dialog_clip_table[0]; i++) {
        if (dialog_clip_table[i].race == race && dialog_clip_table[i].from == from
            && dialog_clip_table[i].to == to && dialog_clip_table[i].kind == kind
            && (random || i != (short)-1)) {
            sum += dialog_clip_table[i].chance;
            if (sum >= sub_06171c() % 100)
                return i;
        }
    }
    return -1;
}

unsigned short dialog_end_and_fight(void)
{
    dialog_fight = 1;
    race_set_flag(dialog_race_char, 4, 1);
    return 0xFFFF;
}

unsigned short dialog_end(void)
{
    return 0xFFFF;
}

unsigned short dialog_end_game_over(void)
{
    dialog_game_over = 1;
    return 0xFFFF;
}

char dialog_is_interactive(void)
{
    return dialog_nested == 0;
}

int dialog_clip_play(int clip)
{
    short stopped = 0;

    if (dialog_nested)
        return 0;
    if (clip == 0)
        return stopped;
    dialog_clip_open(clip);
    while (dialog_clip_frame()) {
        if (poll_event()) {
            stopped = 1;
            break;
        }
    }
    dialog_clip_close();
    poll_input_event();
    return stopped;
}

void dialog_clip_open(int clip)
{
    if (!dialog_nested && clip != dialog_clip_current) {
        if (q_movie_open(build_asset_path(4, clip), 0))
            dialog_clip_current = clip;
        else
            dialog_clip_current = 0;
    }
}

void dialog_clip_reopen(void)
{
    if (!dialog_nested && dialog_clip_current) {
        q_movie_close();
        if (!q_movie_open(build_asset_path(4, dialog_clip_current), 0))
            dialog_clip_current = 0;
    }
}

void dialog_clip_set_after(void (*fn)(void))
{
    dialog_clip_after = fn;
}

void dialog_clip_set_before(void (*fn)(void))
{
    dialog_clip_before = fn;
}

char dialog_clip_frame(void)
{
    if (dialog_nested)
        return 1;
    if (dialog_clip_current) {
        draw_begin();
        if (dialog_clip_before)
            dialog_clip_before();
        q_movie_render_frame();
        q_frame_commit();
        q_movie_sync_frame(0x3C, 0);
        if (dialog_clip_after)
            dialog_clip_after();
        draw_end();
        q_movie_wait_ticks(q_header[0x10]);
    }
    return q_frame_no > 0;
}

void dialog_clip_close(void)
{
    q_movie_close();
    dialog_clip_current = 0;
}
