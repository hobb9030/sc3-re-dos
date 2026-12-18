/* The fleet editor of HyperMelee, drafts: fleet_load_file, fleet_save_file, the catalogue (hover
   row, rows, tooltips), fleet_draw_ship_slot, the nearest
   slot in a direction (logic written; loops and registers differ).
   Tried (rewrite round, 24.11): fleet_draw_ship_slot 13 -> 6 by declaration order (s, x, y,
   buf, pic, k: flash/slot slots and s in eax right); left: the ?: string in ecx instead of edx
   (`!= 0`, flipped ?:, casts - no gain; permute.py 8 rounds - no gain).
   fleet_catalogue_update_row_labels: `unsigned short c` matches the loop body exactly
   (`and edx, 0xffff` after the idiv) but turns the base computation into `sub ax, [mem]`
   (23 lines), so the draft keeps `unsigned c` (14); base as int/unsigned/unsigned short,
   - 6 folded into base, all 48 declaration/statement orders - no gain.
   Matched (rewrite round 2, 24.11): fleet_catalogue_draw_rows, fleet_catalogue_draw_hover_row,
   fleet_slot_find_nearest. Key: the original module calls set_draw_origin WITHOUT a prototype
   (int arguments: `lea edx, [esi + 0x14]`, no movsx), and fleet_slot_find_nearest returns
   short (`found` stored from a short register without movsx, returned as a dword; callers of
   other modules use the result as int, i.e. they had no prototype either) - both are
   redeclared below around the header. Then plain code matched: `unsigned short` i/c/k, the
   hover loop as `for (i = 0; i <= row; i++) { while (...) k++; k++; }` with `top + k`, the
   text y as `(row + 1) * 0x23 + 0x15 - cursor_h - 1`; find_nearest with the early test as
   `if (... != 0) { ... return found; } return -1;`, `ax*ax + ay*ay`, declarations i, found, ay,
   ax, best, d (found by trying all 720 orders).
   fleet_load_file (rewrite round 2): 90 -> 24 lines (--exact) with `int sum`, an index loop for
   the reads (`i = 1..27`, read &melee_player[side][i], add melee_player[side][i]) and the class
   loop as a do-while with `c = 0; n = 0;` before it (a for loop gives the right side reloads
   but swaps the two induction slots [esp+0x10]/[esp+0x14]). Left: the sum induction variable
   starts at side*56 instead of side*56+2 (L2 `[i + 1]`, do-while, pointer forms, k int/short:
   worse), and the do-while form CSEs `side` (one load instead of two, no reload after the
   loop). Declaration orders and types of c/n/i - no gain; permute.py 8 rounds - no gain.
   Matched (wave 4, 24.11): fleet_save_file and fleet_load_file. fleet_save_file returns nothing
   (eax is close_handle's; the caller ignores it - mfleet.h/mfltdlg.c declare int, redefined
   around the include here) and writes `melee_player[side] + 1 + i` for i = 0..26 (the row
   address first, then + 2, end = start + 0x36). fleet_load_file: the same read loop
   (`melee_player[side] + 1 + i`, sum of `[side][i + 1]`) and the class loop as
   `for (c = 0, n = 0; c < 27; c++)` (n = 0 before c = 0 swaps the two zero registers).
   fleet_catalogue_update_row_labels (wave 4): 14 -> 3 lines (--exact, one is the alignment
   filler): no base local - the index `(unsigned short)(ui_button_count - melee_catalogue_buttons
   - 6) + i` is hoisted by the compiler, and then `unsigned short c` gives the original body.
   Left: `mov ebp, 25` is scheduled after the hoisted base instead of first. Tried: n = 25 as a
   local (int/short/ushort), for-init top, for(;;) / !avail / continue forms, two ifs as in
   fleet_catalogue_draw_rows, 9 forms of the index; permute.py 8 rounds - no gain.
   fleet_draw_ship_slot (wave 4): all 720 orders of the 6 declarations, a local for the ?:
   string, if/else, flipped colour ?:, `&buf[0]`, load_font before sprintf - no gain (the
   original computes the buf address for draw_text_shadowed before the sprintf push).
   Near-miss round (24.11): a char *t = buf local (before the call or at the start), &buf[0]
   in sprintf - worse or no change.
*/
#define set_draw_origin set_draw_origin_short
#define fleet_slot_find_nearest fleet_slot_find_nearest_int
#include "../mfleet.h"
#undef set_draw_origin
#undef fleet_slot_find_nearest
void set_draw_origin(int x, int y);  /* the original calls it without the prototype */

void fleet_draw_ship_slot(char redraw, short flash, unsigned short cls, unsigned short slot)
{
    struct mship *s;
    int x;
    int y;
    char buf[16];
    char *pic;
    unsigned k;

    if (redraw)
        draw_begin();
    k = cls * 0x16;
    x = melee_slot_pos[slot].x;
    y = melee_slot_pos[slot].y;
    pic = get_cached_picture(melee_class_info[cls].sprite, 1);
    melee_blit_sprite_scaled(flash, pic + 0xC, x, y, 0x32, 100);
    if (melee_class_info[cls].sprite == 0x80000) {
        pic = get_cached_picture(0x80088, 1);
        melee_blit_sprite_scaled(flash, pic + 0xC, x, y, 0x32, 100);
    }
    if (interface_is_running() && (s = melee_rosters[melee_edit_side][slot]) != 0) {
        sprintf(buf, dat_0a9094, s->crew, s->upgraded ? dat_0a908c : dat_0a9090);
        load_font(2);
        draw_text_shadowed(flash == 0 ? 0 : 0xF, x + 0xF, y + 0x1D, buf);
    }
    if (redraw)
        draw_end();
}

void fleet_catalogue_update_row_labels(void)
{
    unsigned short top, i, c;

    top = melee_catalogue_top[melee_edit_side];
    for (i = 0; i < 7; i++)
        if (i < melee_class_count) {
            while (melee_class_info[c = (top + i) % 25].available == 0)
                top++;
            ui_button_bar[(unsigned short)(ui_button_count - melee_catalogue_buttons - 6) + i].tooltip = melee_ship_defs[c]->tooltip;
        }
}
