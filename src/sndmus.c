/* SC3.EXE 0x65C50-0x65DAF: music_is_playing, music_stop, voice_volume, set_voice_volume,
   voice_stream_open. */
#include "sound.h"

int music_is_playing(short n)
{
    struct audio_slot *s;

    if (music_on && (s = audio_slot_find(1, n)) != 0 && s->handle && (AIL_sequence_status(s->handle) & 4))
        return 1;
    return 0;
}

void music_stop(short n)
{
    struct audio_slot *s;

    if (!music_on)
        return;
    s = audio_slot_find(1, n);
    if (s) {
        AIL_set_sequence_volume(s->handle, 0, 0);
        AIL_stop_sequence(s->handle);
        AIL_release_sequence_handle(s->handle);
        s->handle = 0;
        s->state = 4;
    }
}

unsigned char voice_volume(void)
{
    return voice_level;
}

unsigned char set_voice_volume(unsigned char v)
{
    if (!voice_on)
        return 0;
    return voice_level = v < 0x7F ? v : 0x7F;
}

int voice_stream_open(void *hdr, int *first, unsigned *len)
{
    int h;

    if (!dig_driver_installed)
        return 0;
    h = AIL_allocate_sample_handle(dig_driver);
    if (h) {
        AIL_init_sample(h);
        AIL_set_sample_volume(h, voice_level);
        if (!riff_setup_sample(hdr, h, first, len)) {
            AIL_release_sample_handle(h);
            h = 0;
        }
    }
    return h;
}
