/* Text output, SC3.EXE 0x68150-0x68960: the text module up to draw_glyph (see font.h).
 * All functions match the original byte for byte (wcc386 10.0a -otxn -s -4r).
 * draw_glyph (0x68960) is still the original code: work in progress in wip/draw_glyph.c;
 * the rest of the module is fontcur.c.
 */
#include <stdio.h>
#include "font.h"

void init_text_system(void)
{
    int i;

    cursor_visible = 0;
    for (i = 0; i < 2; i++) {
        font_cache[i].lru = 0;
        font_cache[i].id = -2;
        font_cache[i].widths = 0;
        font_cache[i].kern = 0;
        font_cache[i].bitmap = 0;
    }
    tab_width = 24;
    text_color = 15;
    text_bg = 0;
    outline_color = -1;
    text_x = 0;
    text_y = 0;
    load_font(0);
}

void font_cache_free_all(void)
{
    int i;

    for (i = 0; i < 2; i++)
        font_cache_free_slot(&font_cache[i]);
}

void font_cache_free_slot(struct font *f)
{
    if (f->id != -2) {
        f->id = -2;
        if (f->widths) {
            mem_free(f->widths);
            f->widths = 0;
        }
        if (f->kern) {
            mem_free(f->kern);
            f->kern = 0;
        }
        if (f->bitmap) {
            mem_free(f->bitmap);
            f->bitmap = 0;
        }
    }
    cur_font = font_cache;
}

struct font *font_cache_lru_slot(void)
{
    struct font *f = font_cache;
    int a = font_cache[0].lru;
    int b = font_cache[1].lru;

    if (b > a)
        f++;
    font_cache_free_slot(f);
    return f;
}

struct font *load_font(int n)
{
    int i, fh, size, retried;

    for (i = 0; i < 2; i++)
        font_cache[i].lru++;
    for (i = 0; i < 2; i++) {
        if (font_cache[i].id == (signed char)n && font_cache[i].lang == graphics_mode) {
            font_cache[i].lru = 0;
            cur_font = &font_cache[i];
            goto done;
        }
    }
    cur_font = font_cache_lru_slot();
    retried = 0;
    goto retry;
fail:
    font_cache_free_all();
    file_close(fh);
    if (retried)
        n = -1;
    else
        retried = 1;
retry:
    if (n == -1)
        fh = 0;
    else
        fh = open_asset_file(2, n);
    cur_font->lru = 0;
    cur_font->lang = graphics_mode;
    if (n == -1 || fh == 0) {
        cur_font->id = -1;
        cur_font->f5 = 0;
        cur_font->f6 = 0;
        cur_font->row_bytes = 0;
        cur_font->first = 0;
        cur_font->last = 255;
        cur_font->height = 0;
        cur_font->leading = 16;
        cur_font->width = 8;
        cur_font->gap = 0;
        cur_font->fe = 0;
        goto done;
    }
    cur_font->id = n;
    cur_font->f5 = file_getc(fh);
    cur_font->f6 = file_getc(fh);
    cur_font->row_bytes = file_getc(fh);
    cur_font->first = file_getc(fh);
    cur_font->last = file_getc(fh);
    cur_font->height = file_getc(fh);
    cur_font->leading = file_getc(fh);
    cur_font->width = file_getc(fh);
    cur_font->gap = file_getc(fh);
    cur_font->fe = file_getc(fh);
    size = cur_font->last + 1;
    if (cur_font->width < 0) {
        if ((cur_font->widths = (signed char **)mem_alloc(size)) == 0)
            goto fail;
        mem_set_owner(cur_font->widths, 15);
        file_read(fh, *cur_font->widths, size);
    }
    if (cur_font->gap < 0) {
        if ((cur_font->kern = (signed char **)mem_alloc(size)) == 0)
            goto fail;
        mem_set_owner(cur_font->kern, 15);
        file_read(fh, *cur_font->kern, size);
    }
    size = (cur_font->last - cur_font->first + 1) * cur_font->row_bytes * cur_font->leading;
    if ((cur_font->bitmap = (unsigned char **)mem_alloc(size)) == 0)
        goto fail;
    mem_set_owner(cur_font->bitmap, 15);
    file_read(fh, *cur_font->bitmap, size);
    file_close(fh);
done:
    cursor_w = char_width('M');
    cursor_h = font_line_height();
    cursor_half_w = cursor_w / 2;
    cursor_half_h = cursor_h / 2;
    return cur_font;
}

struct font *current_font(void)
{
    return cur_font;
}

void load_font_palette(int n)
{
    struct font f;
    signed char mask[32];
    long fh, pos, i, size;     /* long: found by permute.py */
    unsigned char *p;

    if (n == -1)
        return;
    fh = open_asset_file(2, n);
    if (fh == 0)
        return;
    f.f5 = file_getc(fh);
    f.f6 = file_getc(fh);
    f.row_bytes = file_getc(fh);
    f.first = file_getc(fh);
    f.last = file_getc(fh);
    f.height = file_getc(fh);
    f.leading = file_getc(fh);
    f.width = file_getc(fh);
    f.gap = file_getc(fh);
    f.fe = file_getc(fh);
    pos = 10;
    if (f.f6 > 1) {
        size = f.last;
        size += 1;
        if (f.width < 0)
            pos += size;
        if (f.gap < 0)
            pos += size;
        pos += (f.last - f.first + 1) * f.row_bytes * f.leading;
        seek_asset(fh, pos);
        file_read(fh, mask, 32);
        p = palette_lut;
        for (i = 0; i < 256; i++, p += 3) {
            if (mask[i / 8] & (1 << (i % 8))) {
                file_read(fh, p, 3);
                palette_dirty = 1;
            }
        }
    }
    file_close(fh);
}

int set_tab_width(int w)
{
    int old = tab_width;

    if (w > 0)
        tab_width = w;
    return old;
}

int font_line_height(void)
{
    if (cur_font->leading > 1)
        return cur_font->leading + cur_font->height;
    return 8;
}

int char_width(unsigned c)
{
    unsigned w;     /* unsigned: found by Tools/rebuild/permute.py */
    switch (c) {
    case 9:
        w = tab_width;
        break;
    case 10:
        w = 0;
        break;
    default:
        if (cur_font->gap < 0) {
            int k = cur_font->kern[0][c];
            w = cur_font->widths[0][c] + ((k >> 4) & 15);
            w += k & 15;
            if (outline_color >= 0)
                w++;
            return w;
        }
        if (cur_font->width < 0)
            w = cur_font->gap + cur_font->widths[0][c];
        else
            w = cur_font->width + cur_font->gap;
        break;
    }
    if (outline_color >= 0)
        w++;
    return w;
}

int text_width(unsigned char *s)
{
    int w = 0;
    s = text_get(s);    /* the parameter is reused: otherwise an extra mov edx,eax */
    while (*s)
        w += char_width(*s++);
    return w;
}

void get_text_colors(int *fg, int *bg)
{
    *fg = text_color;
    *bg = text_bg;
}

void set_text_colors(int fg, int bg)
{
    text_color = fg;
    text_bg = bg;
}

int set_text_outline_color(int c)
{
    int old = outline_color;

    outline_color = c;
    return old;
}

void get_text_pos(int *x, int *y)
{
    if (x)
        *x = text_x;
    if (y)
        *y = text_y;
}

void set_text_pos(int x, int y)
{
    text_x = x;
    text_y = y;
}

void draw_text_shadowed(int color, int x, int y, unsigned char *s)
{
    text_x = x + 1;
    text_y = y + 1;
    text_color = 0;
    text_bg = -1;
    draw_text(s);
    text_color = color;
    text_x = x;
    text_y = y;
    draw_text(s);
}

void draw_text(unsigned char *s)
{
    s = text_get(s);
    if (cur_font->id == -1) {
        fprintf(stderr, (char *)s);
        return;
    }
    while (*s)
        draw_glyph(*s++);
}
