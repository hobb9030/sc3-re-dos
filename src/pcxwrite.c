/* PCX files, SC3.EXE 0x64820-0x64AAF: write_pcx_file. The palette loop of 0x300 entries counts
   with n (the RLE counter), not i: only then the pointer and the index of the first loop (48
   entries) get the registers of the original. */
#include "pcx.h"

int write_pcx_file(char *name, unsigned char *pixels, signed char *pal, int w, int h)
{
    char buf[0x301];
    struct pcx_header hdr;
    int ok;
    int fh, i, y, n, run, c;
    unsigned char *p;

    ok = 1;
    fh = open_handle(name, dat_0abcf8);
    if (fh == 0)
        return 0;
    memset(&hdr, 0, sizeof(hdr));
    hdr.manufacturer = 10;
    hdr.version = 5;
    hdr.encoding = 1;
    hdr.xmax = w - 1;
    hdr.xmin = 0;
    hdr.ymin = 0;
    hdr.ymax = h - 1;
    hdr.bits = 8;
    hdr.hdpi = (w + 2) / 4;
    hdr.vdpi = (h + 2) / 3;
    for (i = 0; i < 48; i++)
        hdr.ega[i] = pal[i] ? pal[i] * 4 + 3 : 0;
    hdr.planes = 1;
    hdr.bytes_per_line = w;
    hdr.hscreen = w;
    hdr.palette_info = 1;
    hdr.vscreen = h;
    buf[0] = 12;
    for (n = 0; n < 0x300; n++)
        buf[n + 1] = pal[n] ? pal[n] * 4 + 3 : 0;
    if (write_handle(fh, (char *)&hdr, sizeof(hdr)) != sizeof(hdr))
        goto fail;
    p = pixels;
    for (y = 0; y < h; y++) {
        n = w;
        while (n > 0) {
            if (n > 1 && p[0] == p[1]) {
                c = *p;
                run = 2;
                n -= 2;
                p += 2;
                while (n > 0 && *p == c) {
                    p++;
                    run++;
                    n--;
                    if (run == 0x3F)
                        break;
                }
                if (!pcx_write_rle_pair(fh, run, c))
                    goto fail;
            } else {
                c = *p++;
                n--;
                if (c >= 0xC0) {
                    if (!pcx_write_rle_pair(fh, 1, c))
                        goto fail;
                } else if (handle_putc(c, fh) < 0)
                    goto fail;
            }
        }
    }
    if (write_handle(fh, buf, sizeof(buf)) == sizeof(buf))
        goto done;
fail:
    remove(name);
    ok = 0;
done:
    if (fh)
        close_handle(fh);
    return ok;
}
