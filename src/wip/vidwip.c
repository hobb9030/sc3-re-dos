/* Drafts of the module of video.c (SC3.EXE 0x6BDC0-0x6D375), not matching yet:
   expand_page_to_24bit (0x6C320), present_screen_cursor (0x6C5E0: one max()
   comparison and one 16-bit add), scroll_rect (0x6CAE0), blit_clipped (0x6CD00),
   blit_engine (0x6CE20: the original keeps more temporaries on the stack, 0x4C
   bytes), blit_surface_raw (0x6D120). Register allocation and stack slots.
   present_screen_cursor (rewrite round, 24.11): `int h` local for the bottom row gives
   the original 32-bit add (30 -> 21 lines) but moves registers in the first loop and the
   end. Tried: y int, unsigned short/short/unsigned h, h + y, cursor_top[j] + h, src->y
   twice, (int)y; max() / `bottom > b ? :` / `b >= bottom ? :` for the mark_dirty_rows
   bound (cmp operands stay swapped).
   Rewrite round 24.11 - one `return` per function: with an early `return 0;` plus the final
   one wcc386 keeps the result in a temp (xor ebx,ebx ... mov eax,ebx) and changes the
   whole layout; the clip test as one nested `if (... && ...) { ... }` (or goto to the
   final return) gives the original's shared `xor eax, eax`.
   scroll_rect: matches that way (52 -> 0).
   blit_clipped: 111 -> 12 lines, all of them in the jump table of blit_engine that lies
   after it (the code itself matches: one return, `short ex, ey` locals for the two
   computed blit_engine arguments); it can leave wip only together with blit_engine.
   expand_page_to_24bit: 108 lines, not changed: the original reloads offs[y] in each
   branch (movzx for room, xor/mov ax for d) and keeps page/d in ecx/edx/eax with ebp;
   if/else instead of the early return, `offs += y`, unsigned y - all worse. 
   Rewrite round, wave 4 (24.11):
   blit_engine 298 -> 119: fresh rewrite + two permute.py runs. Pieces that helped: w and h
   in three steps (`w = sx2 - sx1; w++; w = min(w, sw - sx1); w = min(w, dw - dx);` - the
   original keeps each step in its own temp), `s += -dx; d += -dx;` (one neg for both),
   `switch ((int)mode)`, `*(long *)p = *(long *)p ^ *(long *)q` with `p = d; q = s;` before
   `n = w / 4`, declaration `*d, *s` (d first). Left: stack slots of the w/h temps, h1 is
   kept in memory (the original keeps it in edx), `cmp cx, 5` short switch.
   blit_surface_raw 191 -> 82: `s += -src->x` form, sw/dw loaded before s/d, permute.py
   (loop statement orders), `w = !(A >= B) ? A : B` for the first min. Left: the original
   keeps src->h / dst->h in stack temps ([esp+0Ch], [esp+8]) before the h min and does the
   first multiply before *src->pixels. Tried: int/short/unsigned short locals sh/dh for the
   heights (worse), all min() forms for w (A > B ? B : A, min(B, A), >=, <=).
   expand_page_to_24bit 108 -> 105: `(unsigned char *)0xA0000 + (unsigned)offs[y]` gives the
   two separate loads of offs[y]. Tried: `o = &offs[y]` / `offs + y` pointer, room via
   `(int)` / two-step, 0xA0000u / long forms; permute.py (8 rounds) found nothing. Left:
   the original moves the page pointer to edx for the loops and keeps &offs[y] in edx.
   present_screen_cursor: `cursor_top[j] = y = cursor_src[j]->y; cursor_bottom[j] = y +
   cursor_src[j]->h - 1;` fixes the first loop and the tail (20 plain lines) but is 2
   instructions shorter, so --exact is 30 vs 21 - not kept. The max() compare: 11 forms
   (!(T > S) gives the right cmp order but setle), a local b (int/short) - no.
   text_context_write-like byte register issues are not in this file.
   04.12 (build/v/ss3/tyswp.py): present_screen_cursor with `short y` declared first: fewer
   differing lines (exact + 3 * relocations 111 -> 50). */
#include "../video.h"

void expand_page_to_24bit(unsigned char *page, unsigned short *offs, unsigned char *banks)
{
    unsigned short y;
    int n, room;
    unsigned k;
    unsigned char *d;

    y = dirty_top;
    page += y * 640;
    set_video_bank(banks[y]);
    n = (dirty_bottom - dirty_top + 1) * 1920;
    room = 0xFFFF - offs[y];
    if (n <= room) {
        d = (unsigned char *)0xA0000 + (unsigned)offs[y];
        for (k = room; k >= 3; k -= 3) {
            d[0] = palette_lut[*page * 3] << 2;
            d[1] = palette_lut[*page * 3 + 1] << 2;
            d[2] = palette_lut[*page * 3 + 2] << 2;
            d += 3;
            page++;
        }
        return;
    }
    d = (unsigned char *)0xA0000 + (unsigned)offs[y];
    for (k = room; k >= 3; k -= 3) {
        d[0] = palette_lut[*page * 3] << 2;
        d[1] = palette_lut[*page * 3 + 1] << 2;
        d[2] = palette_lut[*page * 3 + 2] << 2;
        d += 3;
        page++;
    }
    do {
        set_video_bank(-1);
        n -= room;
        room = (unsigned)n < 0xFFFF ? n : 0xFFFF;
        d = (unsigned char *)0xA0000;
        for (k = room; k >= 3; k -= 3) {
            d[0] = palette_lut[*page * 3] << 2;
            d[1] = palette_lut[*page * 3 + 1] << 2;
            d[2] = palette_lut[*page * 3 + 2] << 2;
            d += 3;
            page++;
        }
    } while ((unsigned)n > 0xFFFF);
}

void present_screen_cursor(void)
{
    short y;
    unsigned i;
    int j;
    int h;

    if (dat_0dc2fe && dat_0dc300)
        return;
    if (dirty_top > dirty_bottom)
        return;
    draw_busy++;
    for (i = 0; i < sizeof(cursor_shown); i++) {
        if (cursor_shown[i]) {
            cursor_save[i].x = cursor_src[i]->x;
            cursor_save[i].y = cursor_src[i]->y;
            blit_surface_raw(0, &screen_surface, &cursor_save[i]);
        }
    }
    for (j = 1; j >= 0; j--) {
        if (cursor_shown[j]) {
            blit_surface_raw(4, cursor_src[j], &screen_surface);
            mark_dirty_rows(min(cursor_top[j], cursor_src[j]->y),
                            (cursor_src[j]->y + cursor_src[j]->h - 1 < cursor_bottom[j] ? cursor_bottom[j] : cursor_src[j]->y + cursor_src[j]->h - 1));
            y = cursor_src[j]->y;
            cursor_top[j] = y;
            h = cursor_src[j]->h;
            cursor_bottom[j] = y + h - 1;
        }
    }
    switch (video_mode) {
    case 8:
        copy_page_to_screen_mode8(*screen_surface.pixels, row_offset, row_bank);
        break;
    case 0xB7:
        copy_page_to_screen_b7(*screen_surface.pixels);
        break;
    case 0xB8:
        copy_page_to_screen_b8(*screen_surface.pixels);
        break;
    case 0xB9:
        copy_page_to_screen_b9(*screen_surface.pixels, row_offset, row_bank);
        break;
    case 0x25:
        copy_page_to_vesa_cursor(*screen_surface.pixels, row_offset, row_bank);
        break;
    case 0x26:
        expand_page_to_24bit(*screen_surface.pixels, row_offset, row_bank);
        break;
    }
    for (i = 0; i < sizeof(cursor_shown); i++)
        if (cursor_shown[i])
            blit_surface_raw(0, &cursor_save[i], &screen_surface);
    dirty_top = 480;
    draw_busy--;
    dirty_bottom = 0;
}

int blit_clipped(short mode, struct surface *src, short sx, short sy, short x1, short y1, short x2, short y2)
{
    short ex, ey;

    if (x2 >= clip_left && x1 <= clip_right && y2 >= clip_top && y1 <= clip_bottom) {
        draw_busy++;
        if (x1 < clip_left) {
            sx += clip_left - x1;
            x1 = clip_left;
        }
        if (y1 < clip_top) {
            sy += clip_top - y1;
            y1 = clip_top;
        }
        if (x2 > clip_right)
            x2 = clip_right;
        if (y2 > clip_bottom)
            y2 = clip_bottom;
        ex = x2 + sx - x1;
        ey = sy + y2 - y1;
        blit_engine(mode, src, sx, sy, ex, ey, &screen_surface, x1, y1);
        mark_dirty_rows(y1, y2);
        draw_busy--;
    }
    return 0;
}

int blit_engine(short mode, struct surface *src, short sx1, short sy1, short sx2, short sy2,
                struct surface *dst, short dx, short dy)
{
    unsigned char *d, *s, *p, *q;
    short sw, dw, w, h, n, r;
    unsigned char c;

    draw_busy++;
    if (src->packed && 0 == (src = decompress_surface(src, 0)))
        return -999;
    sw = src->w;
    dw = dst->w;
    s = *src->pixels + sx1 + sy1 * sw;
    d = *dst->pixels + dx + dy * dw;
    w = sx2 - sx1; w++;
    w = min(w, sw - sx1);
    w = min(w, dw - dx);
    if (dx < 0) {
        w += dx;
        s += -dx;
        d += -dx;
    }
    h = sy2 - sy1 + 1;
    h = min(h, src->h - sy1);
    h = min(h, dst->h - dy);
    if (dy < 0) {
        s += -dy * sw;
        d += -dy * dw;
        h += dy;
    }
    switch ((int)mode) {
    case 0:
        while (h-- > 0) {
            memmove(d, s, w);
            s += sw;
            d += dw;
        }
        break;
    case 3:
        r = w & 3;
        while (h-- > 0) {
            p = d;
            q = s;
            n = w / 4;
            while (n > 0) {
                *(long *)p = *(long *)p ^ *(long *)q;
                p += 4;
                q += 4;
                n--;
            }
            n = r;
            while (n > 0) {
                *p = *p ^ *q;
                p++;
                q++;
                n--;
            }
            s += sw;
            d += dw;
        }
        break;
    case 4:
        while (h-- > 0) {
            n = w;
            p = d;
            q = s;
            while (n > 0) {
                if (*q != transparent_color)
                    *p = *q;
                n--;
                p++;
                q++;
            }
            s += sw;
            d += dw;
        }
        break;
    case 5:
        c = get_color();
        while (h-- > 0) {
            n = w;
            p = d;
            q = s;
            while (n > 0) {
                if (*q != transparent_color)
                    *p = c;
                n--;
                p++;
                q++;
            }
            s += sw;
            d += dw;
        }
        break;
    }
    draw_busy--;
    return 0;
}

void blit_surface_raw(int mode, struct surface *src, struct surface *dst)
{
    unsigned char *s, *d, *p, *q;
    short sw, dw, w, h, n, r;
    unsigned char c;

    draw_busy++;
    sw = src->w;
    dw = dst->w;
    s = *src->pixels + dst->x + dst->y * sw;
    d = *dst->pixels + src->x + src->y * dw;
    w = !(src->w - dst->x >= dst->w - src->x) ? src->w - dst->x : dst->w - src->x;
    if (src->x < 0) {
        w += src->x;
        s += -src->x;
        d += -src->x;
    }
    h = min(src->h - dst->y, dst->h - src->y);
    if (src->y < 0) {
        h += src->y;
        s += -src->y * sw;
        d += -src->y * dw;
    }
    switch (mode) {
    case 0:
        while (h-- > 0) {
            memmove(d, s, w);
            s += sw;
            d += dw;
        }
        break;
    case 3:
        r = w & 3;
        while (h-- > 0) {
            p = d;
            q = s;
            n = w / 4;
            while (n > 0) {
                *(long *)p ^= *(long *)q;
                p += 4;
                q += 4;
                n--;
            }
            n = r;
            while (n > 0) {
                *p = *p ^ *q;
                p++;
                q++;
                n--;
            }
            s += sw;
            d += dw;
        }
        break;
    case 4:
        while (h-- > 0) {
            n = w;
            p = d;
            q = s;
            while (n > 0) {
                if (*q != transparent_color)
                    *p = *q;
                n--;
                p++;
                q++;
            }
            s += sw;
            d += dw;
        }
        break;
    case 5:
        c = get_color();
        while (h-- > 0) {
            n = w;
            p = d;
            q = s;
            while (0 < n) {
                if (*q != transparent_color)
                    *p = c;
                n--;
                p++;
                q++;
            }
            s += sw;
            d += dw;
        }
        break;
    }
    draw_busy--;
}
