/* The orbit view, drafts: orbit_update_suitability (0x1DD20: the suitability bars of the crew
   races at a point of the surface), orbit_draw_colony_dig (registers of x2 and y), the counters
   of the cargo, crew and ship slots (the original computes y2 - 1 before set_color and keeps it
   on the stack); race_colony_icon and race_digsite_icon (both match, but the jump
   table of each sits at the end of the function before it, 0x1E564 and 0x1E5B4, so they go with
   orbit_draw_ship_counters).
   Rewrite round, 24.11: orbit_draw_crew_counters matches (`short i` with `(unsigned)i < 17`,
   x1++/x2--/y2 - 1 right after reading the widget, `y = y2 - cursor_h` before set_color).
   orbit_draw_colony_dig 15 -> 7: `y--` before sprintf, `yy = y - cursor_h` after it; left: x2
   and y swap ecx/esi (tried all declaration orders, unsigned types, block-scope locals, the
   order of the two reads; permute.py 8 rounds: nothing). orbit_draw_resource_counters 23 -> 18:
   `x1++; y = y2 - cursor_h; yb = y2 - 1;` before set_color; left: yb gets ecx, the original
   keeps it in a stack slot (frame 0x14). Tried: all declaration orders, yb before y, y2--
   forms, set_color inside the fill_rect argument list, labels as barriers, `yb + 1 - cursor_h`
   for the text; permute.py 8 rounds: nothing (its `unsigned id` is worse).
   Rewrite round 2, 24.11 (fresh from the asm): orbit_update_suitability 153 -> 0: the
   in-range test first (`orbit_planet != -1 && p.x >= 0 && p.x < 0x255 && ...`), the out-of-range
   branch as the else; `orbit_suit_point.x != p.x || orbit_suit_point.y != p.y` with the global
   first (the other operand order keeps p.x/p.y in eax instead of edi/ebx/ecx); the item in a
   `signed char id` local; `r != (signed char)-1` for the byte cmp; `v <= 0x21`/`v <= 0x43`;
   `bar_set_value(i, v > 1 ? v : 1)` / `bar_set_value(i, 0)` in the two arms.
   orbit_draw_ship_counters 98 -> 7 (plus the jump table bytes after it, which only differ by
   the module offset): no o/text locals, `x1 = w->x1 + 1; y2 = w->y2 - 1;` at the read, index
   `i + 0x22 + row * 17`, `itoa(m)` before `strcat(text, sep)`, char arrays declared max, crew,
   text; then permute.py: declaration order `i, row` and `s` last fixed the row/i registers.
   Left: the original loads x2 into ecx (fill_rect's 4th argument) before the res_dispatch call
   and y2 into ebx before load_font; ours does both one call later. Tried (no change): nested
   ifs, m in block scope, m after load_font, (signed char) cast on type, operand order of the
   fill_rect y, order of the three widget reads, fill_rect/set_color/load_font/res_dispatch
   without a prototype; char/int/unsigned char m are worse.
   Rewrite round, wave 4 (24.11): orbit_draw_colony_dig matches (7 -> 0): `x2--; x2 -=
   text_width(buf); set_text_pos(x2, yy + 1);` (the x arithmetic as statements on x2 moves it to
   ecx). orbit_draw_ship_counters matches (13 -> 0, together with race_colony_icon and
   race_digsite_icon in one file from 0x1E3C0): `y = y2 - cursor_h` before set_color in an
   inner block `{ int y = ...; set_color(0); fill_rect(2, x1, y, x2, y2); }` (with y at the top
   the row/i slots swap; 1500 declaration orders do not fix that), declarations `short row;
   short i;`. orbit_draw_resource_counters stays 18 (17 by try.py): in the original yb lives
   in a stack slot computed before set_color; ours keeps it in ecx (sunk after the call, or in
   ecx when computed first). Tried (wave 4, no change): set_color inside each fill_rect
   argument, yb/y in inner blocks (6 forms), yb first, text y through y/yb/y2 -= cursor_h,
   short yb, x2-- around the call; search.py over declarations + line orders (2000): nothing. */
#include "../orbdraw.h"

void orbit_draw_resource_counters(void)
{
    char buf[12];
    short i;
    signed char id;
    struct widget2 *w;
    struct object *o;
    int x1;
    int x2;
    int y2;
    int y;
    int yb;

    for (i = 0; (unsigned)i < 3; i++) {
        w = widget2_ptr_checked(i);
        x1 = w->x1;
        x2 = w->x2;
        y2 = w->y2;
        id = orbit_top_items[i];
        o = object_get(id);
        if (o != 0 && o->pic != 0) {
            load_font(2);
            x1++;
            y = y2 - cursor_h;
            yb = y2 - 1;
            set_color(0);
            fill_rect(2, x1, y, x2 - 1, yb);
            set_text_colors(0xF, -1);
            itoa(o->count, buf, 10);
            set_text_pos(x2 - text_width(buf), y2 - cursor_h);
            draw_text(buf);
        }
    }
}
