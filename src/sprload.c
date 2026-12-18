/* Sprites from picture packs, SC3.EXE 0x63FA0-0x642AA (module of sprite.c):
   free an array, draw a picture by id, blit one sprite into another, load a
   picture into a sprite (compressed or not). */
#include "sprite.h"

void sprite_array_free(struct sprite *a, int n)
{
    int i;

    if (a == 0)
        return;
    for (i = 0; i < n; i++)
        sprite_free(&a[i]);
}

int draw_picture_id(unsigned id)
{
    struct sprite *s;

    s = get_cached_picture(id, 1);
    if (!s->used)
        return 0;
    draw_sprite(s);
    return 1;
}

int sprite_draw_picture_into(struct sprite *dst, unsigned id)
{
    struct sprite s;

    s = sprite_init();
    if (!load_sprite(&s, id))
        return 0;
    sprite_blit_into(dst, &s);
    sprite_free(&s);
    return 1;
}

void sprite_blit_into(struct sprite *dst, struct sprite *src)
{
    struct surface *f, *d;
    short x, y, x2, y2, dx, dy;

    if (dst == 0 || src == 0 || dst->magic != SPRITE_MAGIC || src->magic != SPRITE_MAGIC)
        return;
    f = next_sprite_frame(src);
    x = f->x;
    y = f->y;
    x2 = x + f->w - 1;
    y2 = y + f->h - 1;
    d = next_sprite_frame(dst);
    dx = d->x;
    dy = d->y;
    if (d->packed)
        return;
    blit_engine(src->mode, f, x, y, x2, y2, d, dx, dy);
}

int sprite_set_keep_packed(int keep)
{
    int old;

    old = sprite_keep_packed;
    sprite_keep_packed = keep;
    return old;
}

int load_sprite_unpacked(struct sprite *s, unsigned id)
{
    int old, r;

    old = sprite_set_keep_packed(0);
    r = load_sprite(s, id);
    sprite_set_keep_packed(old);
    return r;
}

int load_sprite_packed(struct sprite *s, unsigned id)
{
    int old, r;

    old = sprite_set_keep_packed(1);
    r = load_sprite(s, id);
    sprite_set_keep_packed(old);
    return r;
}

int load_sprite(struct sprite *s, unsigned id)
{
    unsigned char **pixels;
    struct surface *u;

    if (s == 0 || s->magic != SPRITE_MAGIC)
        return 0;
    if (s->used)
        return 0;
    s->id = id;
    if (!read_picture_header(id))
        return 0;
    if (picture_header.w != 0 && picture_header.h != 0) {
        if ((pixels = mem_alloc(picture_header.size)) == 0)
            return 0;
        init_surface(&s->surf, pixels, picture_header.x, picture_header.y,
                     picture_header.w, picture_header.h, picture_header.size);
        s->surf.packed = (char)(picture_header.w * picture_header.h != picture_header.size) != 0;
        if (file_read(picture_file, *pixels, picture_header.size) != picture_header.size) {
            sprite_free(s);
            return 0;
        }
        if (!sprite_keep_packed && s->surf.packed) {
            if ((u = decompress_surface(&s->surf, 1)) == 0)
                return 0;
            s->surf = *u;
        }
        mem_set_owner(s->surf.pixels, s->surf.packed ? 9 : 10);
    }
    s->used = 1;
    s->frames = &s->surf;
    s->mode = picture_header.mode;
    return 1;
}
