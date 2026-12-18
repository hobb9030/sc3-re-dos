/* Battle sprites, SC3.EXE 0x3E380-0x3E61F: freeing and loading the frames of a sprite set
   (sprite_set_load_frames found by permute.py). */
#include "sprset.h"

void sprite_set_free_frames(struct sprite_set *s)
{
    if (s->sets1) {
        sprite_array_free(s->sets1, s->count);
        free(s->sets1);
        s->sets1 = 0;
    }
    if (s->sets2) {
        sprite_array_free(s->sets2, s->count);
        free(s->sets2);
        s->sets2 = 0;
    }
}

void sprite_set_load_frames(struct sprite_set *s)
{
    unsigned id;
    int i, j;

    if (s != &dat_0c1994[0] && (s->sets1 == 0 || s->sets2 == 0)) {
        if (dat_0c21f8 == 0)
            dat_0c21f8 = mem_add_owner(0, dat_0a969c);
        if (s->sets1 == 0) {
            s->sets1 = malloc(s->count * sizeof(struct sprite));
            if (s->sets1) {
                ptr_set_owner(s->sets1, dat_0c21f8);
                for (i = 0; i < s->count; i++)
                    s->sets1[i] = sprite_init();
                id = s->pic1;
                for (i = 0; i < s->count; i++) {
                    if (dat_0c1200) {
                        if (load_sprite_sequence(&s->sets1[i], id, s->frames, 2) != s->frames) {
                            sprite_set_free_frames(s);
                            return;
                        }
                    } else if (s->frames != load_sprite_sequence(&s->sets1[i], id, s->frames, 1)) {
                        sprite_set_free_frames(s);
                        return;
                    }
                    id += s->frames;
                }
            }
        }
        if (s->sets2 == 0) {
            s->sets2 = malloc(s->count * sizeof(struct sprite));
            if (s->sets2) {
                ptr_set_owner(s->sets2, dat_0c21f8);
                for (i = 0; i < s->count; i++)
                    s->sets2[i] = sprite_init();
                id = s->pic2;
                for (i = 0; i < s->count; i++) {
                    if (dat_0c1201) {
                        if (load_sprite_sequence(&s->sets2[i], id, s->frames, 2) != s->frames) {
                            sprite_set_free_frames(s);
                            return;
                        }
                    } else if (load_sprite_sequence(&s->sets2[i], id, s->frames, 1) != s->frames) {
                        sprite_set_free_frames(s);
                        return;
                    }
                    id += s->frames;
                }
            }
        }
    }
}
