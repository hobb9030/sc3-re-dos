/* SC3.EXE 0x66460-0x6650F: sfx_duration_ms, sfx_set_volume. */
#include "sound.h"

unsigned sfx_duration_ms(short n)
{
    struct audio_slot *s;

    if (sound_on && (s = audio_slot_prepare(2, n, 1)) != 0 && s->state == 2)
        return riff_duration_ms(*(void **)s->data);
    return 0;
}

void sfx_set_volume(short n, unsigned char v)
{
    struct audio_slot *s;

    if (!sound_on)
        return;
    s = audio_slot_find(2, n);
    if (s && s->state == 3) {
        s->volume = v < 0x7F ? v : 0x7F;
        AIL_set_sample_volume(s->handle, (unsigned char)((s->volume * sound_level + 0x7F) >> 7));
    }
}
