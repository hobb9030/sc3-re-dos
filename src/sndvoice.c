/* SC3.EXE 0x65E30-0x65FBF: sample_stop_release, voice_play. */
#include "sound.h"

void sample_stop_release(int h)
{
    if (dig_driver_installed && h) {
        AIL_stop_sample(h);
        AIL_release_sample_handle(h);
    }
}

int voice_play(short n)
{
    struct voice_rec r;
    int first;
    int h;
    void *packed;
    unsigned short dec, i;

    packed = 0;
    dec = 0;
    if (!voice_on || poll_event())
        return 0;
    seek_handle(sound_bank_handle, voice_dir_lookup(n), 0);
    if ((unsigned)read_handle(sound_bank_handle, (char *)&r, sizeof(r)) < sizeof(r))
        return 0;
    if ((voice_remaining = r.length) == 0)
        return 0;
    h = voice_stream_open(r.wav, &first, &voice_remaining);
    if (h && first && voice_remaining) {
        if (r.format != 0) {
            packed = malloc(r.packed);
            if (packed == 0 || (unsigned)read_handle(sound_bank_handle, packed, r.packed) < r.packed
                    || (dec = adpcm_decoder_new(r.format, r.packed, packed)) == 0)
                goto fail;
            for (i = 0; i < 4u; i++)
                if (voice_streams[i].sample == 0) {
                    voice_streams[i].sample = h;
                    voice_streams[i].decoder = dec;
                    break;
                }
            if (i >= 4u)
                goto fail;
        }
        return h;
    }
fail:
    if (h)
        sample_stop_release(h);
    if (packed)
        free(packed);
    if (dec)
        adpcm_decoder_free(dec);
    return 0;
}
