/* Sound, SC3.EXE 0x64C50-0x66A5B (see sound.h).
   voice_stream_feed, music_start, play_sfx: match (medium round, wave 4, 24.11).
   voice_stream_feed: the clamp as `if (n < voice_buf_size) m = n; else m = voice_buf_size;`
   (as voice_stream_refill). music_start/play_sfx: `s->handle = AIL_allocate_...(..);
   if (!s->handle) return ...;` - the assignment inside the `if` puts the temps of the
   following AIL calls in other registers; music_start also takes the audio_slot_find
   result into its own local p.
   voice_enable: 12 lines - the original moves on into ah and keeps old in al (ours on in al,
   old in ah). Tried (wave 4): on/old compare order, if/else and ?: stores, early return,
   goto, a copy of on, char/int/unsigned char for parameter, local and result (header
   compiled out), permute.py 8 rounds - all keep on in al.
   sfx_fade: 76 -> 12 lines: `steps = to - from; steps = steps < 0 ? -steps : steps;` (an
   `abs()` call showed the slot layout; `if (steps < 0) steps = -steps;` keeps steps in a
   register), `v * sound_level`, no diff local. Left: stack slots of s/from and the hoisted
   to - from (original: from 0xC, s 8, diff 4; ours s 0xC, diff 8, from 4) - 120 declaration
   orders, loop expression forms, `!s` - no change; permute.py 8 rounds - none.
   Tried (wave 4): 6 forms of the loop expression x `to != from`, a diff local d (with and
   without hoisting), a delay local t = ms / steps, an accumulator k += to - from, nested ifs,
   goto done, `if (v < 0x7F) ... else ...` - none below 12 (R3: from must be used more).
   Near-miss round (24.11): search.py --decls --split (120 orders) - no change. voice_enable:
   10 more forms in the snippet compiler (?: store, assignment in the if, a copy v, early
   return, store before the test, if/else stores) - all keep on in al. */
#include "../sound.h"

char voice_enable(char on)
{
    char old;

    old = voice_on;
    if (on != old) {
        if (on)
            on = voice_available;
        voice_on = on;
    }
    return old;
}

void sfx_fade(short n, unsigned char v, int ms)
{
    struct audio_slot *s;
    int from, to, steps, i;

    if (!sound_on)
        return;
    s = audio_slot_find(2, n);
    if (s == 0 || s->state != 3)
        return;
    from = (s->volume * sound_level + 0x7F) >> 7;
    s->volume = v < 0x7F ? v : 0x7F;
    to = (v * sound_level + 0x7F) >> 7;
    if (from != to) {
        steps = to - from;
        steps = steps < 0 ? -steps : steps;
        for (i = 0; i <= steps; i++) {
            AIL_set_sample_volume(s->handle, (unsigned char)(i * (to - from) / steps + from));
            delay_ticks(ms / steps);
        }
    }
    AIL_set_sample_volume(s->handle, to);
}
