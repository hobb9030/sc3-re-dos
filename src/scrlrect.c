/* SC3.EXE 0x6CAE0-0x6CCAF: scroll_rect. */
#include "video.h"

int scroll_rect(short x1, short y1, short x2, short y2, short dx, short dy)
{
    short h, n, row;

    if (x2 - x1 + 1 + dx >= clip_left && dx <= clip_right
            && y2 - y1 + 1 + dy >= clip_top && dy <= clip_bottom) {
    draw_busy++;
    if (dx < clip_left) {
        x1 += clip_left - dx;
        dx = clip_left;
    }
    if (dy < clip_top) {
        y1 += clip_top - dy;
        dy = clip_top;
    }
    if (x2 - x1 + 1 + dx > clip_right)
        x2 = x1 + (clip_right - dx);
    if (y2 - y1 + 1 + dy > clip_bottom)
        y2 = clip_bottom - dy + y1;
    h = y2 - y1 + 1;
    if (y1 >= dy) {
        blit_engine(0, &screen_surface, x1, y1, x2, y2, &screen_surface, dx, dy);
    } else {
        row = dy + h - 1;
        n = h;
        while (n-- > 0) {
            blit_engine(0, &screen_surface, x1, y2, x2, y2, &screen_surface, dx, row);
            row--;
            y2--;
        }
    }
    mark_dirty_rows(dy, dy + h - 1);
    draw_busy--;
    }
    return 0;
}
