/* Dig sites, drafts: digsite_advance (0x28110). digsite_begin is in digbegin.c.
   Rewrite round (24.11): 50 -> 27 differing lines (--exact). Two pointer copies (q = result,
   p = q; the second half through q) and the needed amount in a local give the original's
   ebx/ecx pair and the divisor 100 spilled to [esp]. Left: the flags byte is read once into dl
   (CSE of the two bitfield tests); the original tests [eax+0Bh] and [ebx+0Bh] separately, and
   so i lands in ecx instead of esi.
   Tried (rewrite round, 24.11): flags.w & 2/4 (word loads), (x & 2) == 2, (unsigned char)/(char)
   casts (worse); nested ifs, continue, q/p mixed in the two tests, == 1/!= 0 forms (same 25);
   all 720 declaration orders (same); permute.py 8 rounds (nothing). */
#include "../digsite.h"

void digsite_advance(void)
{
    struct digsite *q, *p;
    unsigned i;
    int dt, add, n;

    dt = (get_ticks() - digsite_ticks) / 1000;
    digsite_ticks = get_ticks();
    for (i = 0; i < 28; i++) {
        q = digsite_get(i);
        p = q;
        if (p->flags.b.begun && !p->flags.b.done) {
            add = p->amount * dt * p->rate / 100 * 100 / 100;
            if (add <= 1)
                add = 1;
            p->progress += add;
            ui_post_event(0x4000, 0x10);
            n = q->needed;
            if (q->progress >= n) {
                q->flags.b.done = 1;
                q->progress = n;
                ui_post_event(0x4000, 0x11);
                digsite_collect();
            }
        }
    }
}
