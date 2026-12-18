/* SC3.EXE 0x65B90-0x65C4F: music_start. */
#include "sound.h"

struct audio_slot *music_start(void)
{
    struct audio_slot *s;
    struct audio_slot *p;

    if (!music_on)
        return 0;
    p = audio_slot_find(1, music_current);
    if (p && p->state == 3)
        return 0;
    music_stop(-2);
    s = audio_slot_prepare(1, music_current, 1);
    if (s && s->state == 2) {
        s->handle = AIL_allocate_sequence_handle(mdi_driver);
        if (!s->handle)
            return 0;
        AIL_init_sequence(s->handle, s->data, 0);
        AIL_set_sequence_loop_count(s->handle, 0);
        AIL_start_sequence(s->handle);
        s->state = 3;
    }
    return s;
}
