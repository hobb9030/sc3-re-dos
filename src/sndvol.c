/* SC3.EXE 0x660B0-0x6636F: voice_stop, voice_play_blocking, sound_volume, set_sound_volume,
   sample_eos_callback, sfx_lock, sfx_unlock, sfx_prepare, sfx_prepare_list. */
#include "sound.h"

void voice_stop(int h)
{
    unsigned short i;
    void *p;

    if (!h)
        return;
    for (i = 0; i < 4u; i++)
        if (h == voice_streams[i].sample) {
            if ((p = adpcm_decoder_free(voice_streams[i].decoder)) != 0)
                free(p);
            voice_streams[i].sample = 0;
            voice_streams[i].decoder = 0;
            break;
        }
    sample_stop_release(h);
}

int voice_play_blocking(short n, void (__cdecl *fn)(int h))
{
    int h;
    short stop;

    h = voice_play(n);
    stop = 0;
    while (voice_stream_refill(h)) {
        if (fn)
            fn(h);
        if (!(AIL_sample_status(h) & 4))
            break;
        if ((stop = poll_event()) != 0)
            break;
    }
    voice_stop(h);
    return stop;
}

unsigned char sound_volume(void)
{
    return sound_level;
}

unsigned char set_sound_volume(unsigned char v)
{
    struct audio_slot *s;
    unsigned i;

    if (!sound_on)
        return 0;
    sound_level = v < 0x7F ? v : 0x7F;
    for (i = 0; i < 16; i++) {
        s = &audio_slot_pool[i];
        if (s->kind == 2 && s->state == 3)
            AIL_set_sample_volume(s->handle, (unsigned char)((s->volume * sound_level + 0x7F) >> 7));
    }
    return sound_level;
}

void __cdecl sample_eos_callback(int h)
{
    struct audio_slot *s;
    unsigned i;

    for (s = audio_slot_pool, i = 0; i < 16; i++, s++)
        if (h == s->handle) {
            AIL_stop_sample(s->handle);
            AIL_release_sample_handle(s->handle);
            s->handle = 0;
            s->state = 4;
            mem_unlock(s->data);
            return;
        }
}

void sfx_lock(short n)
{
    struct audio_slot *s;

    if (sound_on && (s = audio_slot_prepare(2, n, 1)) != 0 && s->data) {
        s->locked = 1;
        s->age = 0;
    }
}

void sfx_unlock(short n)
{
    struct audio_slot *s;

    if (sound_on && (s = audio_slot_prepare(2, n, 1)) != 0 && s->data) {
        s->locked = 0;
        s->age = 0x7FFF;
    }
}

void sfx_prepare(short n)
{
    if (sound_on)
        audio_slot_prepare(2, n, 1);
}

void sfx_prepare_list(short *list, int n)
{
    int i;

    if (!sound_on)
        return;
    for (i = 0; i < n; i++)
        audio_slot_prepare(2, list[i], 1);
}
