/* SC3.EXE 0x65FC0-0x660AF: voice_stream_refill. */
#include "sound.h"

char voice_stream_refill(int h)
{
    int b, got;
    unsigned want;
    unsigned short dec, i;

    dec = 0;
    if (!h)
        return 0;
    if ((b = AIL_sample_buffer_ready(h)) == -1)
        return 1;
    for (i = 0; i < 4u; i++)
        if (h == voice_streams[i].sample) {
            dec = voice_streams[i].decoder;
            break;
        }
    if (dec) {
        got = adpcm_decode_stream(dec, voice_buf_size, voice_buf[b]);
        voice_remaining -= got;
    } else {
        if (voice_remaining < voice_buf_size)
            want = voice_remaining;
        else
            want = voice_buf_size;
        got = read_handle(sound_bank_handle, voice_buf[b], want);
        voice_remaining -= got;
        if (got != want)
            return 0;
    }
    AIL_load_sample_buffer(h, b, voice_buf[b], got);
    return 1;
}
