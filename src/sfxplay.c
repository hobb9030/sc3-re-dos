/* SC3.EXE 0x66370-0x6645F: play_sfx. */
#include "sound.h"

void play_sfx(short n, int loops, void *eos)
{
    struct audio_slot *s;

    if (!sound_on)
        return;
    s = audio_slot_prepare(2, n, 1);
    if (s == 0 || s->state != 2)
        return;
    s->handle = AIL_allocate_sample_handle(dig_driver);
    if (!s->handle)
        return;
    AIL_init_sample(s->handle);
    s->volume = sound_level;
    AIL_set_sample_volume(s->handle, s->volume);
    mem_lock(s->data);
    AIL_set_sample_file(s->handle, *(void **)s->data, s->size);
    if (eos)
        AIL_register_EOS_callback(s->handle, eos);
    else
        AIL_register_EOS_callback(s->handle, sample_eos_callback);
    AIL_set_sample_loop_count(s->handle, loops);
    AIL_start_sample(s->handle);
    s->state = 3;
}
