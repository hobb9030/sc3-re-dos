/* SC3.EXE 0x647F0 (see pcx.h): one RLE run of a PCX file. */
#include "pcx.h"

int pcx_write_rle_pair(int fh, int count, int c)
{
    if (handle_putc(count & 0x3F | 0xC0, fh) < 0 || handle_putc(c, fh) < 0)
        return 0;
    return 1;
}
