/* SC3.EXE 0x3DAF0-0x3DD0F: sprite_scale_blit. */
#include "surface.h"

extern short clip_left, clip_top, clip_right, clip_bottom;

void sprite_scale_blit(struct surface *dst, struct surface *src, int pct)
{
    int m;
    int y2;
    int y;
    int n;
    int xstep;
    int d;
    int xe;
    int x;
    int sh;
    int xerr0;
    int x2;
    int sp;
    int ystep;
    int ye;
    int yerr;
    int cnt;
    int sx;
    int err;
    unsigned char *srow;
    unsigned char *s;
    unsigned char *drow;
    unsigned char *dp;
    int sy;
    int sw;

    sx = 0;
    sy = 0;
    sw = src->w - 1;
    sh = src->h - 1;
    if (sw < 1 || sh < 1)
        return;
    x = 0;
    y = 0;
    x2 = x + dst->w - 1;
    y2 = y + dst->h - 1;
    if (clip_left > x2 && clip_right < x && clip_top > y2 && clip_bottom < y)
        return;
    n = x2 - x;
    xstep = n ? n * 2 : 1;
    xe = sw * 2;
    xerr0 = xe - n;
    if (x < clip_left) {
        d = clip_left - x;
        n -= d;
        sx = d * 100 / pct;
    } else if (n + x > clip_right)
        n = clip_right - x;
    if (n <= 0)
        return;
    m = y2 - y;
    if (m)
        ystep = m * 2;
    else
        ystep = 1;
    ye = sh * 2;
    yerr = ye - m;
    if (y < clip_top) {
        d = clip_top - y;
        m -= d;
        sy = d * 100 / pct;
    } else if (m + y > clip_bottom)
        m = clip_bottom - y;
    if (m <= 0)
        return;
    sp = src->w;
    srow = *src->pixels + sy * sp + sx;
    drow = *dst->pixels;
    dp = drow;
    do {
        s = srow;
        cnt = n;
        err = xerr0;
        do {
            *dp++ = *s;
            while (err >= 0) {
                err -= xstep;
                s++;
            }
            err += xe;
        } while (--cnt >= 0);
        while (yerr >= 0) {
            yerr -= ystep;
            srow += sp;
        }
        yerr += ye;
        drow += dst->w;
        dp = drow;
    } while (--m >= 0);
}
