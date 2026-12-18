/* The fleet editor of HyperMelee, SC3.EXE 0x39510-0x399AF: fleet_catalogue_scroll - the ship
   catalogue (rows of 0x23 pixels in the box x1, y1 - x2, y2) scrolled by n pixels; the rows that
   come in (the next available ship class below, the previous one above; melee_catalogue_top is
   the class of the top row, modulo 25) are drawn: the frame (picture 0x31), the icon of the
   class and its cost when the row shows enough.
   Rewrite round (24.11): 162 -> 2 differing lines (--exact; a 3rd is the alignment filler).
   Found: set_draw_origin is called through an (int, int) prototype here (x1 zero-extended,
   base - 1 unextended), so x1 and y1 are unsigned short (set_clip_rect keeps its short
   prototype: movsx); offset += n as its own statement, then base = y1 + offset; old = offset
   += n; offset -= 0x23 before base -= 0x23; n >= 1 / n <= -1; declarations c, base, old.
   Left: the first compare - "cursor_h - 0x22 <= offset" (kept) gets the registers right but
   emits cmp edx, eax / jg; "offset >= cursor_h - 0x22" gets the cmp right but swaps eax/edx.
   Tried (rewrite round, 24.11): 8 forms of each of the two compares (64 pairs), (int) casts,
   cursor_h - 0x23 + 1, other forms of the text y; permute.py 8 rounds (its metric prefers the
   swapped cmp). The (int, int) prototype is made with a #define around mfleet.h - when the file
   moves, mfleet.h (or this file's own declaration) has to give set_draw_origin int params.
   Wave 4 (24.11): the original's first compare is `offset >= cursor_h - 0x22` with the bound
   in edx (in the second block the same compare has it in eax) - a register tie, not the form. */
#define set_draw_origin set_draw_origin_proto
#include "../mfleet.h"
#undef set_draw_origin
void set_draw_origin(int x, int y);

extern int cursor_h;

void fleet_catalogue_scroll(short n, unsigned short x1, unsigned short y1, short x2, short y2)
{
    char buf[60];
    short c, base, old;

    set_clip_rect(x1, y1, x2, y2);
    load_font(2);
    set_text_outline_color(-1);
    set_text_colors(0xF, -1);
    if (n >= 1) {
        scroll_rect(x1, y1, x2, y2 - n, x1, y1 + n);
        melee_catalogue_offset += n;
        base = y1 + melee_catalogue_offset;
        while (!melee_class_info[c = melee_catalogue_top[melee_edit_side]].available)
            melee_catalogue_top[melee_edit_side] = (melee_catalogue_top[melee_edit_side] + 24) % 25;
        set_draw_origin(x1, base - 1);
        draw_sprite(get_cached_picture(0x31, 1));
        set_draw_origin(x1 + 1, base);
        draw_sprite(get_cached_picture(melee_class_info[c].icon, 1));
        if (cursor_h - 0x22 <= melee_catalogue_offset) {
            sprintf(buf, dat_0a9088, melee_class_info[c].cost);
            set_text_pos(0x27C - text_width(buf), base + 0x23 - cursor_h - 1);
            draw_text(buf);
        }
        if (melee_catalogue_offset >= 1) {
            do
                c = melee_catalogue_top[melee_edit_side] = (melee_catalogue_top[melee_edit_side] + 24) % 25;
            while (!melee_class_info[c].available);
            melee_catalogue_offset -= 0x23;
            base -= 0x23;
            set_draw_origin(x1, base - 1);
            draw_sprite(get_cached_picture(0x31, 1));
            set_draw_origin(x1 + 1, base);
            draw_sprite(get_cached_picture(melee_class_info[c].icon, 1));
            if (melee_catalogue_offset >= cursor_h - 0x22) {
                sprintf(buf, dat_0a9088, melee_class_info[c].cost);
                set_text_pos(0x27C - text_width(buf), base + 0x23 - cursor_h - 1);
                draw_text(buf);
            }
        }
    } else if (n <= -1) {
        scroll_rect(x1, y1 - n, x2, y2 + 1, x1, y1);
        old = melee_catalogue_offset += n;
        base = y1 + melee_catalogue_offset + 0xF5;
        while (!melee_class_info[c = (melee_catalogue_top[melee_edit_side] + 7) % 25].available)
            melee_catalogue_top[melee_edit_side] = (melee_catalogue_top[melee_edit_side] + 1) % 25;
        set_draw_origin(x1, base - 1);
        draw_sprite(get_cached_picture(0x31, 1));
        set_draw_origin(x1 + 1, base);
        draw_sprite(get_cached_picture(melee_class_info[c].icon, 1));
        if (melee_catalogue_offset <= -0x22) {
            sprintf(buf, dat_0a9088, melee_class_info[c].cost);
            set_text_pos(0x27C - text_width(buf), base - cursor_h + 0x22);
            draw_text(buf);
        }
        melee_catalogue_offset %= 0x23;
        if (melee_catalogue_offset != old) {
            do
                c = melee_catalogue_top[melee_edit_side] = (melee_catalogue_top[melee_edit_side] + 26) % 25;
            while (!melee_class_info[c].available);
            base += 0x23;
            set_draw_origin(x1, base - 1);
            draw_sprite(get_cached_picture(0x31, 1));
            set_draw_origin(x1 + 1, base);
            draw_sprite(get_cached_picture(melee_class_info[c].icon, 1));
            if (melee_catalogue_offset <= -0x22) {
                sprintf(buf, dat_0a9088, melee_class_info[c].cost);
                set_text_pos(0x27C - text_width(buf), base - cursor_h + 0x22);
                draw_text(buf);
            }
        }
    }
    reset_clip_rect();
    set_draw_origin(0, 0);
}
