/* Vector math, SC3.EXE 0x41860-0x418EF: the length of a vector (16.16, a bitwise square root
   that the original inlines as assembler). The angle of a vector, a 16.16 number as text and
   the integer square root are drafts in wip/vecwip.c. */
#include <stdlib.h>

extern int tan_table[129];
extern short fixstr_index;
extern char fixstr_buf[4][64];

int fixmul(int a, int b);
#pragma aux fixmul = "imul edx" "shrd eax,edx,16" "adc eax,0" parm [eax] [edx] value [eax] modify [edx];
int fixdiv(int a, int b);
#pragma aux fixdiv = "xor eax,eax" "shrd eax,edx,16" "sar edx,16" "idiv ebx" parm [edx] [ebx] value [eax] modify [edx];

char *itoa(int value, char *buf, int radix);

/* bitwise square root of a 16.16 number: an assembler routine inlined by the original */
int fixsqrt(int s);
#pragma aux fixsqrt = 0x31 0xC0 0xBB 0x00 0x00 0x00 0x40 0x89 0xCA 0x29 0xDA 0x7C 0x14 0x29 0xC2 0x7C 0x10 0x89 0xD1 0xD1 0xE8 0x09 0xD8 0xC1 0xEB 0x02 0x75 0xEB 0xC1 0xE0 0x08 0xEB 0x0A 0xD1 0xE8 0xC1 0xEB 0x02 0x75 0xDF 0xC1 0xE0 0x08 0x90 parm [ecx] value [eax] modify [ebx ecx edx];

int vec_length(int x1, int y1, int x2, int y2)
{
    x2 -= x1;
    y2 -= y1;
    x2 = fixmul(x2, 0x8000);
    y2 = fixmul(y2, 0x8000);
    return fixmul(fixsqrt(fixmul(x2, x2) + fixmul(y2, y2)), 0x20000);
}
