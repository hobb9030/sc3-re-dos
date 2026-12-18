/* SC3.EXE 0x6BD40-0x6BD6B: copy_skip. */
#include "mem.h"

unsigned char *copy_skip(unsigned char *d, unsigned char *s, int n, int key)
{
    unsigned char *p;

    p = d;
    while (n-- != 0) {
        if (*s != (unsigned char)key)
            *p++ = *s++;
        else {
            p++;
            s++;
        }
    }
    return s;
}
