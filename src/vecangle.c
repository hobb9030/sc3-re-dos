/* SC3.EXE 0x41760-0x4185F: vec_angle_from_xy - the angle of a vector, 0..255, by a binary
   search in a table of tangents. Returns unsigned short (the callers take eax); `a = x ? 0x40 :
   0` for y == 0; `if (hi < 0x80 && ...) a = hi; else a = lo;`. */
#include <stdlib.h>

extern int tan_table[129];
extern short fixstr_index;
extern char fixstr_buf[4][64];

int fixmul(int a, int b);
#pragma aux fixmul = "imul edx" "shrd eax,edx,16" "adc eax,0" parm [eax] [edx] value [eax] modify [edx];
int fixdiv(int a, int b);
#pragma aux fixdiv = "xor eax,eax" "shrd eax,edx,16" "sar edx,16" "idiv ebx" parm [edx] [ebx] value [eax] modify [edx];

char *itoa(int value, char *buf, int radix);

unsigned short vec_angle_from_xy(int x, int y)
{
    int t;
    unsigned short a;
    unsigned short lo, hi, mid;

    if (y == 0) {
        a = x ? 0x40 : 0;
    } else if (abs(y) < 0x10000 && abs(x) > abs(y) << 6) {
        a = 0x40;
    } else {
        t = fixdiv(x, y);
        if (t >= 0) {
            hi = 0x40;
            lo = 0;
        } else {
            lo = 0x41;
            hi = 0x80;
        }
        while (hi - lo > 1) {
            mid = (hi + lo) / 2;
            if (t < tan_table[mid])
                hi = mid;
            else if (t > tan_table[mid])
                lo = mid;
            else {
                hi = mid;
                lo = mid;
            }
        }
        if (hi < 0x80 && t - tan_table[lo] > tan_table[hi] - t)
            a = hi;
        else
            a = lo;
    }
    if (x < 0)
        a += 0x80;
    return a;
}
