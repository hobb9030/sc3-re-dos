/* WORK IN PROGRESS - not compiled by build.py (src/wip/ is not scanned).
 * draw_glyph, SC3.EXE 0x68960-0x68EC0 (1376 bytes): the logic is complete (tab/newline,
 * clipping, background, 1 bpp and 8 bpp glyphs, outline); same size as the original, 442 bytes
 * differ. Almost all of them come from one thing: the stack slots of `bits` and `row` are
 * swapped (original: bits at [esp], row at [esp+0x2C]; [esp] has no disp8, so every access
 * differs). Slot order does not follow declaration order, names or types; it reacts to the IR
 * (comparison forms, number of references, loop structure). `n >= 3` instead of `n > 2` puts
 * the h-2 slot where the original has it but gives cmp 3/jl instead of cmp 2/jle.
 * What helped: `src += row_bytes - rowlen` (no skip variable), `bits = *src++` inside the
 * branches, the inner mask loop as `for (; mask > 1 && n > 0; omask >>= 1, ...)` (mask first:
 * the body goes out of line as in the original), the "last bit" tail as `if (n > 1) {...} else`.
 * Open Watcom cg (bld/cg/c/temps.c AssignOtherLocals, intel/c/x86temps.c TempAllocBefore):
 * memory locals are sorted by size, otherwise kept in the order of the Names[N_TEMP] list
 * (new names are prepended, namelist.c); the first one gets the highest slot. So the swap
 * means `bits` and `row` reach the code generator in the other order than in the original.
 * 24.11 (slot model, Tools/rebuild/README.md): `bits` and `row` are multi-block, so they are
 * ordered by weighted use counts (loops x20 per level), not by declarations - swapping the two
 * declarations (row first, bits last) changed nothing, as the model predicts for different
 * counts. bits (used in the depth-3 mask loop) should outrank row; the original has row above,
 * so either `bits` is split (SplitVars makes a new temp per disjoint live range: separate
 * variables in the 1 bpp / 8 bpp / outline loops?) or the size sort reorders them.
 * Compiles with try.py from a copy with an 8.3 name (draw_glyph.c is too long for DOS):
 * 27 lines --exact, all from the bits/row swap.
 * Note the original's own bug, kept on purpose: in outline mode an 8 bpp glyph does not
 * advance p/src to the next screen row.
 */
#include "../font.h"

void draw_glyph(int c)
{
    unsigned char *src, *p;
    unsigned bits, mask, omask, cur, prev;
    short y0;
    int w, adv, h, k, row_bytes, rowlen, n, y, row;

    y0 = text_y;
    if (cursor_visible)
        text_cursor_invert();
    switch (c) {
    case 9:
        text_x += tab_width - text_x % tab_width;
        if (text_x < 639)
            break;
        /* fall through: past the right edge */
    case 10:
        text_x = 0;
        text_y += cursor_h;
        break;
    default:
        w = cur_font->width < 0 ? cur_font->widths[0][c] : cur_font->width;
        if (cur_font->gap < 0) {
            k = cur_font->kern[0][c];
            adv = w + ((k >> 4) & 15) + (k & 15);
        } else {
            adv = w + cur_font->gap;
        }
        if (text_x < 0 || text_y < 0 || 639 - w < text_x || 479 - cursor_h < text_y)
            break;
        h = cur_font->leading;
        if (text_bg >= 0 && outline_color < 0) {
            set_color(text_bg);
            fill_rect_engine(text_x, text_y, text_x + adv - 1, text_y + cursor_h - 1, 2);
        }
        if (cur_font->gap < 0) {
            k = (k >> 4) & 15;
            text_x += k;
            adv -= k;
        }
        if (c >= cur_font->first && c <= cur_font->last) {
            src = *cur_font->bitmap + (c - cur_font->first) * cur_font->row_bytes * h;
            row_bytes = cur_font->row_bytes;
            if (cur_font->f6 == 1)
                rowlen = (w + 7) / 8;
            else
                rowlen = w;
            p = get_pixel_addr(text_x, text_y);
            if (outline_color < 0) {
                for (y = h; y > 0; y--) {
                    if (cur_font->f6 == 1) {
                        n = w;
                        while (n > 0) {
                            bits = *src++;
                            for (mask = 0x80; mask && n > 0; mask >>= 1) {
                                if (bits & mask)
                                    *p = text_color;
                                p++;
                                n--;
                            }
                        }
                    } else {
                        for (n = w; n > 0; n--) {
                            bits = *src++;
                            if (bits != 0xFF)
                                *p = bits;
                            p++;
                        }
                    }
                    src += row_bytes - rowlen;
                    p += screen_pitch - w;
                }
            } else {
                w += 2;
                h += 2;
                for (row = 0; row < h; row++) {
                    if (cur_font->f6 == 1) {
                        prev = 0;
                        cur = 0;
                        if (row > 1)
                            cur = src[-row_bytes];
                        if (row < h - 1)
                            cur |= *src;
                        if (row > 0 && row < h - 2)
                            cur |= src[row_bytes];
                        if (row > 0 && row < h - 1)
                            bits = *src++;
                        else {
                            src++;
                            bits = 0;
                        }
                        if ((prev & 3) || (cur & 0x80))
                            *p = outline_color;
                        n = w - 1;
                        p++;
                        while (n > 0) {
                            if (bits & 0x80)
                                *p = text_color;
                            else if ((prev & 1) || (cur & 0xC0))
                                *p = outline_color;
                            omask = 0xE0;
                            mask = 0x40;
                            p++;
                            n--;
                            for (; mask > 1 && n > 0; omask >>= 1, mask >>= 1, p++, n--) {
                                if (bits & mask)
                                    *p = text_color;
                                else if (cur & omask)
                                    *p = outline_color;
                            }
                            if (n > 0) {
                                prev = cur;
                                cur = 0;
                                if (n >= 3) {
                                    if (row > 1)
                                        cur = src[-row_bytes];
                                    if (row < h - 1)
                                        cur |= *src;
                                    if (row > 0 && row < h - 2)
                                        cur |= src[row_bytes];
                                }
                                if (bits & 1)
                                    *p = text_color;
                                else if ((prev & 3) || (cur & 0x80))
                                    *p = outline_color;
                                n--;
                                p++;
                                if (n > 1) {
                                    if (row > 0 && row < h - 1)
                                        bits = *src++;
                                    else {
                                        src++;
                                        bits = 0;
                                    }
                                } else
                                    bits = 0;
                            }
                        }
                        p += screen_pitch - w;
                        if (row > 0)
                            src += row_bytes - rowlen;
                        else
                            src -= rowlen;
                    } else {
                        for (n = w; n > 0; n--) {
                            bits = *src++;
                            if (bits != 0xFF)
                                *p = bits;
                            p++;
                        }
                    }
                }
            }
        }
        text_x += adv;
        if (outline_color >= 0)
            text_x++;
    }
    if (cursor_visible)
        text_cursor_invert();
    mark_dirty_rows(y0, text_y + cursor_h - 1);
}
