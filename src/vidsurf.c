/* Surfaces, SC3.EXE 0x6C830-0x6CAD5 (module of video.c): create, initialise,
   decompress, release, clip rectangle, fill. */
#include "video.h"

short create_surface(struct surface *s, short x, short y, short w, short h)
{
    unsigned char **pixels;
    unsigned size;

    size = w * h;
    if ((pixels = mem_alloc(size)) == 0)
        return -26;
    memset(*pixels, 0, size);
    init_surface(s, pixels, x, y, w, h, size);
    return 0;
}

short init_surface(struct surface *s, unsigned char **pixels, short x, short y, short w, short h, unsigned size)
{
    s->packed = 0;
    s->x = x;
    s->y = y;
    s->w = w;
    s->h = h;
    s->pixels = pixels;
    s->size = size;
    mem_set_owner(s->pixels, 6);
    return 0;
}

struct surface *decompress_surface(struct surface *s, short in_place)
{
    int r;

    release_surface_pixels(&unpack_surface);
    if (create_surface(&unpack_surface, s->x, s->y, s->w, s->h)) {
        if (in_place)
            release_surface_pixels(s);
        return 0;
    }
    mem_lock(unpack_surface.pixels);
    mem_lock(s->pixels);
    r = lz_huff_decompress_chunked(s->size, s->w * s->h, *unpack_surface.pixels, *s->pixels);
    mem_unlock(unpack_surface.pixels);
    mem_unlock(s->pixels);
    if (r) {
        release_surface_pixels(&unpack_surface);
        if (in_place)
            release_surface_pixels(s);
        return 0;
    }
    if (in_place) {
        mem_free(s->pixels);
        s->pixels = unpack_surface.pixels;
        s->size = unpack_surface.size;
        s->packed = 0;
        unpack_surface.pixels = 0;
    } else {
        s = &unpack_surface;
    }
    return s;
}

int release_surface_pixels(struct surface *s)
{
    if (s == 0)
        return -28;
    if (s->pixels == 0) {
        if (s->w == 0 && s->h == 0)
            return 0;
        return -28;
    }
    mem_free(s->pixels);
    s->pixels = 0;
    return 0;
}

void set_clip_rect(short x1, short y1, short x2, short y2)
{
    clip_left = x1 < 0 || x1 > 639 ? 0 : x1;
    clip_top = y1 < 0 || y1 > 479 ? 0 : y1;
    clip_right = x2 < 0 || x2 > 639 ? 639 : x2;
    clip_bottom = y2 < 0 || y2 > 479 ? 479 : y2;
}

int clear_screen(short color)
{
    dirty_top = 0;
    dirty_bottom = 479;
    fill_surface(&screen_surface, color);
    return 0;
}

int fill_surface(struct surface *s, short color)
{
    if (s && s->pixels) {
        memset(*s->pixels, color, s->size);
        return 0;
    }
    return -28;
}
