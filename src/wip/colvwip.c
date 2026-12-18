/* The colony view, drafts: colony_view_handle_event (0x18310; the module starts with its jump
   table at 0x182F0; the original reloads colony_view_colony at every use, ours keeps the
   stored value in edx), colony_draw_efficiency_panel (x = cursor_w; x = x * 3 + 0x1FE;
   fixes the register of cursor_w; left: in the second block the original moves y/x to
   ebx/edx after sprintf, not before; permute.py 14 rounds: nothing),
   colony_draw_object_counts (y2 - 1 kept on the stack, the object id read as a byte and
   sign-extended).
   Rewrite round, 24.11: colony_draw_efficiency_panel matches with an unused label before the
   second draw_text_shadowed (a basic-block boundary stops the scheduler from hoisting the moves of
   x/y above the sprintf call). colony_draw_object_counts 30 -> 28: `id = colony_count_objects[i]`
   through a signed char, `x1++; y = y2 - cursor_h; yb = y2 - 1;` before set_color; left: yb gets
   ecx (the original keeps it in a stack slot, frame 0x14). Tried: declaration orders, the
   statement orders of x1/y/yb, set_color inside the argument list, y2-- forms, labels as
   barriers (same forms in orbit_draw_resource_counters).
   Rewrite round, 24.11 (colony_view_handle_event, 31 lines, unchanged): two causes - ours keeps
   colony_view_colony in edx after the store (the original re-reads the global at every use,
   even between two loads with no call), and in the inner switch on e->f8 the original merges
   cases 0, 1 with the call of case 4 but gives case 2 its own call and epilogue (ours merges
   all three). Tried: `(struct colony *)(int)colony_find(..)`, `*&colony_view_colony = ...`,
   a pointer to the global, the global defined here, as a struct field or a 1-element array
   (via #define), `(signed char)-1`, `return` in case 2, case 3 before case 5; permute.py 8
   rounds (only reorders the cases). */
#include "../colview.h"

void colony_view_handle_event(struct ev *e)
{
    unsigned char k;

    colony_view_colony = colony_find(orbit_planet);
    switch (e->type) {
    case 1:
        break;
    case 0x4000:
        if (e->key >= 1 && e->key <= 3)
            colony_draw_object_counts();
        break;
    case 0x40:
        if (colony_view_colony->building == -1) {
            k = race_get_kind(colony_view_colony->race);
            widget2_set_picture(3, colony_build_none_pics[k]);
            widget3_set_flags(0, 0x80, 0);
        } else
            widget2_set_picture(3, colony_facilities[colony_view_colony->building].pic2);
        colony_update_facility_slider(e->key);
        colony_select_facility(e->key);
        play_sfx(0xF1C, 1, 0);
        break;
    case 0x80:
        colony_view_open();
        break;
    case 0x100:
        colony_view_close();
        break;
    case 0x10:
        colony_view_redraw();
        break;
    case 0x20:
        colony_update_sliders();
        break;
    case 0x400:
        colony_toggle_redraw();
        break;
    case 0x2000:
        switch (e->key) {
        case 5:
            colony_view_colony->prio[colony_slider_actions[e->f8]] = slider_get_value(e->f8);
            colony_update_facility_numbers(0);
            break;
        case 3:
            switch (e->f8) {
            case 0:
                interface_set_mode(1);
                break;
            case 1:
                interface_set_mode(2);
                break;
            case 2:
                interface_set_mode(3);
                break;
            case 4:
                interface_set_mode(6);
                break;
            }
            break;
        }
        break;
    }
}

void colony_draw_object_counts(void)
{
    char buf[12];
    short i;
    signed char id;
    struct widget2 *w;
    struct object *o;
    int x1, x2, y2;
    int y, yb;

    for (i = 0; i < 3; i++) {
        w = widget2_ptr_checked(i + 6);
        x1 = w->x1;
        x2 = w->x2;
        y2 = w->y2;
        id = colony_count_objects[i];
        o = object_get(id);
        if (o != 0 && o->f2 != 0) {
            load_font(2);
            x1++;
            y = y2 - cursor_h;
            yb = y2 - 1;
            set_color(0);
            fill_rect(2, x1, y - 1, x2 - 1, yb);
            set_text_colors(0xF, -1);
            itoa(o->count, buf, 10);
            set_text_pos(x2 - text_width(buf), y2 - cursor_h);
            draw_text(buf);
        }
    }
}
