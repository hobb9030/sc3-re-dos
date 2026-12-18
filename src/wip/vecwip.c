/* Vector math, drafts (SC3.EXE 0x418F0-0x41A03): a 16.16 number as text, an integer square
   root (Newton). vec_angle_from_xy is in vecangle.c (30.11), vec_length in vecmath.c.
   isqrt32: wcc386 knows x = 0x10000 > 1 and drops the first test, then rotates the
   loop; the original keeps the test at the top (cmp ebx,1; jbe) and jumps back to it.
   while/for/do/goto forms, x < 2, init in the declaration or the for, int x with
   unsigned casts all fold the same way.
   Tried (near round, 24.11), isqrt32: while with comma condition, /4 and /2, `n > (t >>= 2)`,
   goto out of the loop, if/else continue, `x > 1 && n <= t`, an unused label before/inside the
   loop (block boundary) - the first test is still folded (5 lines).
   fix_to_str (04.12, build/v/ss3/tyswp.py): n and i declared before buf: 16 -> 8 lines; left
   frac and i in each other's registers (original frac in ebx, i in edx); declaration orders,
   the forms of the fraction loop and frac = (unsigned short)v do not swap them. */
#include <stdlib.h>

extern int tan_table[129];
extern short fixstr_index;
extern char fixstr_buf[4][64];

int fixmul(int a, int b);
#pragma aux fixmul = "imul edx" "shrd eax,edx,16" "adc eax,0" parm [eax] [edx] value [eax] modify [edx];
int fixdiv(int a, int b);
#pragma aux fixdiv = "xor eax,eax" "shrd eax,edx,16" "sar edx,16" "idiv ebx" parm [edx] [ebx] value [eax] modify [edx];

char *ltoa(long value, char *buf, int radix);   /* the original calls ltoa (0x6E406), not itoa */

char *fix_to_str(int v, short digits)
{
    int n;
    int i;
    char *buf;
    int frac;

    buf = fixstr_buf[fixstr_index];
    if ((unsigned)++fixstr_index >= 4)
        fixstr_index = 0;
    ltoa(v >> 16, buf, 10);
    for (n = 0; buf[n]; n++)
        ;
    if (digits > 0) {
        buf[n++] = '.';
        frac = v & 0xFFFF;
        for (i = 0; i < digits; i++) {
            frac *= 10;
            buf[n++] = (frac >> 16) + '0';
            frac &= 0xFFFF;
        }
    }
    buf[n] = 0;
    return buf;
}

unsigned isqrt32(unsigned n)
{
    unsigned x, t;
    unsigned short i;

    x = 0x10000;
    t = 0xFFFFFFFF;
    for (;;) {
        if (x <= 1)
            break;
        t >>= 2;
        x >>= 1;
        if (n > t)
            break;
    }
    for (i = 0; i < 8; i++) {
        t = ((x >> 1) + n) / x + x + 1 >> 1;
        if (t == x)
            break;
        x = t;
    }
    return t;
}
