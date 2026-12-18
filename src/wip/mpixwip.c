/* Battle collisions, drafts: melee_sprites_overlap (0x3FE10) - the part of the box (x0, y0)-
   (x1, y1) that both sprites cover: the pixels of the first (its top left corner at ax, ay) are
   copied to a scratch buffer, then compared with the pixels of the second; a pixel opaque in
   both, or an area of more than 8100 pixels, is a hit at the centre of the box.
   State: 4 bytes differ - the inner loop keeps j and d in swapped registers (ebx/edx); found:
   w and h stored as dwords but used as short, the buffer address in its own variable that both
   loops start from, pointers walked in the inner loop. Beware of permute.py here: it twice
   proposed `px < 0u` (never true for a short) and its 200-run behaviour check let it through.
   Tried (rewrite round, 24.11): the pointer roles swapped between the loops (s for the buffer,
   d for the second sprite), j as px/py/a new short, d as buf/a new pointer, locals for *d,
   (short)w, (short)h, sb->w and the centre; permute.py 8 rounds (score 41 unchanged).
   Tried without effect (23.11): every place of each declaration, order and form of the three
   increments, for/while/continue/nested-if forms of the inner loop, reusing i or k as j.
   Near round (24.11): not retried beyond reading - every listed lever (declaration places,
   variable reuse, loop forms) is in the list above; left: j/d in edx/ebx swapped. */
#include <stdlib.h>
#include <string.h>
#include "../mship.h"
#include "../surface.h"

extern unsigned char dat_0e6070[];  /* scratch: the pixels of the first sprite */

int melee_sprites_overlap(int x0, int y0, int x1, int y1, int ax, int ay, struct surface *sa, int bx, int by, struct surface *sb, struct hitpt *at)
{
    short h;
    short px;
    short py;
    short i;
    short j;
    short k;
    unsigned char *p;
    unsigned char *buf;
    unsigned char *s;
    unsigned char *d;
    unsigned char *q;
    unsigned short w;

    w = fixmul(x1 - x0 + 0x10000, 0x5D63) >> 16;
    h = fixmul(y1 - y0 + 0x10000, 0x5D63) >> 16;
    if ((short)w < 1 || (short)h < 1)
        return 0;
    if ((unsigned)((short)w * (short)h) > 0x1FA4) {
        at->x = (x0 + x1) / 2;
        at->y = (y0 + y1) / 2;
        return 1;
    }
    buf = dat_0e6070;
    px = fixmul(x0 - ax, 0x5D63) >> 16;
    if (px < 0)
        px = 0;
    py = fixmul(y0 - ay, 0x5D63) >> 16;
    if (py < 0)
        py = 0;
    s = *sa->pixels + px + py * sa->w;
    d = buf;
    i = 0;
    while ( i < (short)h) {
        memcpy(d, s, (short)w);
        s += sa->w;
        i++;
        d += (short)w;
    }
    px = fixmul(x0 - bx, 0x5D63) >> 16;
    if (px < 0)
        px = 0;
    py = fixmul(y0 - by, 0x5D63) >> 16;
    if (py < 0)
        py = 0;
    p = buf;
    q = *sb->pixels + px + py * sb->w;
    k = 0;
    while ( k < (short)h) {
        d = p;
        s = q;
        j = 0;
        while ( j < (short)w) {
            if (*d != 0xFF && *s != 0xFF) {
                at->x = (x0 + x1) / 2;
                at->y = (y0 + y1) / 2;
                return 1;
            }
            d += 1;
            s++;
            j++;
        }
        q += sb->w;
        p += (short)w;
        k++;
    }
    return 0;
}
