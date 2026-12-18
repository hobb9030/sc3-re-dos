/* sprite_free, SC3.EXE 0x63EE0-0x63F94 (module of sprite.c). Not matching yet:
   2 bytes - in the else arm wcc386 puts i * 0x11 in eax and frames in ebx, the
   original the other way round. Tried: frames + i, i + frames, &i[frames], i++
   inside the call, continue, nested ifs, while loops, long i, a local frames
   pointer, the compare operands swapped; permute.py 12 rounds - no change.
   Tried (rewrite round, 24.11): else-arm first (inverted test), i += 1, ++i + continue,
   &frames[i++], nested ifs, j = i + 1 local (i = j), unsigned/short i,
   frames[i + 1].pixels == frames[i].pixels - none better.
   Near-miss round (24.11): char * + i * sizeof cast, goto next, &frames[0] + i, a local f
   assigned in the else arm, `i < used - 1`, a while loop with i += 2 - none better. */
#include "../sprite.h"

void sprite_free(struct sprite *s)
{
    int i;

    if (s == 0 || s->magic != SPRITE_MAGIC || !s->used)
        return;
    if (s->frames) {
        if (s->frames == &s->surf) {
            release_surface_pixels(s->frames);
        } else {
            for (i = 0; i < s->used; i++) {
                if (i + 1 < s->used && s->frames[i].pixels == s->frames[i + 1].pixels) {
                    release_surface_pixels(&s->frames[i]);
                    i++;
                } else {
                    release_surface_pixels(&s->frames[i]);
                }
            }
            free(s->frames);
        }
    }
    s->id = 0;
    s->used = 0;
    s->cur = 0;
    s->frames = 0;
    memset(&s->surf, 0, sizeof(s->surf));
    s->mode = 0;
}
