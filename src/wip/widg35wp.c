/* GUI widgets of kind 3 (sliders), drafts: widget3_drag_update (0x26650), widget3_thumb_rect
   (0x267E0; the two rectangles swap stack slots, the order of the half sizes) - the value of a slider from the mouse
   position while its thumb is dragged, the rectangle of the thumb (proportional to the visible
   part of the range, or half the slider wide with flags 0x20/0x40).
   Tried (wave 3, 24.11), rewritten from the asm: widget3_drag_update 114 -> 9: thumb width
   in a local `w` (t is not written), `if (span) ... else value = min` (computation first),
   a second `span2` for the vertical half (gives the separate MAX temp of the first half).
   Left: n*0x26 in edx instead of ecx before the call to widget3_thumb_rect; 24 orders of
   the four loads x 3 declaration orders, 24 orders of w/span/pos/span2, rect declared
   later, six forms of the clamp expression - no gain (permute.py cannot run: struct
   argument). widget3_thumb_rect 78 -> 11: `struct rect r; struct rect t;` kept, a
   separate `range2` for the 0x20/0x40 part, declarations `hw, range, hh, range2, w, h`,
   range2 computed before w and h, the else branch stores t.x1 first. Left: `q + r.x1` is
   added in eax with r.x1 loaded into ecx (ours: r.x1 into edx, then lea) in both halves
   of the 0x20 part; local p / `+=` / nested assignment / r.x1 first - no gain,
   permute.py 8 rounds - no gain.
   Near-miss round (24.11): widget3_drag_update - a pointer tp = &t (before the loads or in
   the declaration), a rect pointer / widget pointer for the four loads, an int copy k of n -
   no change or worse (the index must land in ecx so that `mov edx, esp` can go first). */
#pragma pack(1)
struct point {
    short x, y;
};
struct rect {
    int x1, y1, x2, y2;
};
struct widget3 {                        /* 0x26 bytes */
    struct rect r;                      /* +0x00 */
    int step;                           /* +0x10 */
    int min;                            /* +0x14 */
    int value;                          /* +0x18 */
    int max;                            /* +0x1C */
    unsigned short flags;               /* +0x20: 4 vertical, 8 horizontal */
    char *label;                        /* +0x22 */
};
#pragma pack()

#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern struct widget3 dat_0e5400[20];

char widget3_test_flags(int n, unsigned short f);
void widget3_thumb_rect(int n, struct rect *out);

void widget3_drag_update(int n, struct point p)
{
    struct rect t;
    int x1, y1, x2, y2;
    int w, span, pos, span2;

    x1 = dat_0e5400[n].r.x1;
    y2 = dat_0e5400[n].r.y2;
    y1 = dat_0e5400[n].r.y1;
    x2 = dat_0e5400[n].r.x2;
    widget3_thumb_rect(n, &t);
    if (widget3_test_flags(n, 8)) {
        w = t.x2 - t.x1;
        span = x2 - x1 - w;
        pos = MIN(MAX(p.x - x1 - w / 2, 0), span);
        if (span)
            dat_0e5400[n].value = (dat_0e5400[n].max - dat_0e5400[n].min - dat_0e5400[n].step) * pos / span
                + dat_0e5400[n].min;
        else
            dat_0e5400[n].value = dat_0e5400[n].min;
    }
    if (widget3_test_flags(n, 4)) {
        w = t.y2 - t.y1;
        span2 = y2 - y1 - w;
        pos = MIN(MAX(p.y - y1 - w / 2, 0), span2);
        if (span2)
            dat_0e5400[n].value = (dat_0e5400[n].max - dat_0e5400[n].min - dat_0e5400[n].step) * pos / span2
                + dat_0e5400[n].min;
        else
            dat_0e5400[n].value = dat_0e5400[n].min;
    }
}

void widget3_thumb_rect(int n, struct rect *out)
{
    struct rect r;
    struct rect t;
    int hw;
    int range;
    int hh;
    int range2;
    int w;
    int h;

    r.x1 = dat_0e5400[n].r.x1;
    r.y1 = dat_0e5400[n].r.y1;
    r.x2 = dat_0e5400[n].r.x2;
    r.y2 = dat_0e5400[n].r.y2;
    t = r;
    if (widget3_test_flags(n, 0x10) && (range = dat_0e5400[n].max - dat_0e5400[n].min) != 0) {
        if (widget3_test_flags(n, 8)) {
            t.x1 = (dat_0e5400[n].value - dat_0e5400[n].min) * (r.x2 - r.x1) / range + r.x1;
            t.y1 = r.y1;
            t.x2 = t.x1 + dat_0e5400[n].step * (r.x2 - r.x1) / range;
            t.y2 = r.y2;
        } else {
            t.x1 = r.x1;
            t.y1 = (dat_0e5400[n].value - dat_0e5400[n].min) * (r.y2 - r.y1) / range + r.y1;
            t.x2 = r.x2;
            t.y2 = t.y1 + dat_0e5400[n].step * (r.y2 - r.y1) / range;
        }
    }
    if (widget3_test_flags(n, 0x20) || widget3_test_flags(n, 0x40)) {
        range2 = dat_0e5400[n].max - dat_0e5400[n].min;
        w = r.x2 - r.x1;
        h = r.y2 - r.y1;
        hh = h / 2;
        hw = w / 2;
        if (range2 != 0) {
            if (widget3_test_flags(n, 8)) {
                t.x1 = (w - hh) * (dat_0e5400[n].value - dat_0e5400[n].min) / range2 + r.x1;
                t.x2 = t.x1 + hh;
            } else {
                t.y1 = (h - hw) * (dat_0e5400[n].value - dat_0e5400[n].min) / range2 + r.y1;
                t.y2 = hw + t.y1;
            }
        } else if (widget3_test_flags(n, 8)) {
            t.x1 = r.x1;
            t.x2 = r.x1 + hh;
        } else {
            t.y1 = r.y1;
            t.y2 = r.y1 + hw;
        }
    }
    *out = t;
}
