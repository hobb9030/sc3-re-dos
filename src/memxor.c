/* Memory manager module, SC3.EXE 0x6BD00-0x6BD40 (see mem.h): XOR of a buffer
   with a byte or with another buffer. memxor2 ends in the epilogue of memxor. */
#include "mem.h"

void memxor(unsigned char *p, int c, int n)
{
    while (n-- != 0)
        *p++ ^= c;
}

unsigned char *memxor2(unsigned char *d, unsigned char *s, int n)
{
    while (n-- != 0)
        *d++ ^= *s++;
    return d;
}
