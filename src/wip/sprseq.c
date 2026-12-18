/* Sprite sequences and copies, SC3.EXE 0x642B0-0x645B7 (module of sprite.c).
   capture_rect and clone_sprite match: the short result of create_surface goes into an
   int local (`r = create_surface(...); if (r)`) - that local fixes the stack slots.
   Not matching yet: load_sprite_sequence - registers of count (loaded before
   sprite_init here, after it in the original), 10 bytes. Tried: n = 0 / while / decl
   order / count > n; (rewrite round, 24.11) while (n < count && load_sprite()),
   for(;;) with break, if/else around the inner loop, n = 0 before sprite_init,
   frames[n] = ...; n++, a surface pointer local, do/while under if (count > 0),
   j declared first; permute.py 8 rounds - no change.
   Near round (24.11): tmp in an inner block (declared/initialised there), a count copy local,
   `count > n`, `repeat > j`, the n<count check moved out of the inner for: count still loaded
   into ecx before sprite_init (original: esi after it). */
#include "../sprite.h"

int load_sprite_sequence(struct sprite *s, unsigned id, int count, int repeat)
{
    struct sprite tmp;
    int n, j;

    if (s == 0 || s->magic != SPRITE_MAGIC)
        return 0;
    if (s->used)
        return 0;
    s->id = id;
    if (count < 2) {
        s->frames = &s->surf;
    } else {
        if ((s->frames = malloc(count * sizeof(struct surface))) == 0)
            return 0;
        ptr_set_owner(s->frames, 8);
    }
    tmp = sprite_init();
    for (n = 0; n < count; ) {
        if (!load_sprite(&tmp, id))
            break;
        for (j = 0; j < repeat && n < count; j++) {
            s->frames[n++] = tmp.surf;
            id++;
        }
        tmp.used = 0;
    }
    s->used = n;
    s->mode = picture_header.mode;
    return n;
}
