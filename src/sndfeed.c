/* SC3.EXE 0x65DB0-0x65E2F: voice_stream_feed. */
#include "sound.h"

void voice_stream_feed(int h, void *src, unsigned n)
{
    int b;
    unsigned m;

    if (!dig_driver_installed || !h || !src)
        return;
    while ((b = AIL_sample_buffer_ready(h)) == -1)
        ;
    if (n < voice_buf_size)
        m = n;
    else
        m = voice_buf_size;
    memcpy(voice_buf[b], src, m);
    AIL_load_sample_buffer(h, b, voice_buf[b], m);
}
