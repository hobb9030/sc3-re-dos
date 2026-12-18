/* SC3.EXE 0x3E0D0-0x3E37F: melee_draw_world_rect, melee_draw_world_line. */
#include "sprset.h"

void melee_draw_world_rect(int x1, int y1, int x2, int y2, int color)
{
    int w, h;
    int sx, sy, ex, ey;

    if (dat_0c1978 && color != 0) {
        w = x2 - x1;
        h = y2 - y1;
        sx = (melee_world_to_screen_x(x1) >> 16) * 0x1C8 / dat_0c198c + 0x5C;
        sy = (melee_world_to_screen_y(y1) >> 16) * 0x1C8 / dat_0c198c + 0x18;
        ex = sx + (w >> 16) * 0x1C8 / dat_0c198c;
        ey = sy + (h >> 16) * 0x1C8 / dat_0c198c;
        set_color(abs(color));
        fill_rect_engine(sx, sy, ex, ey, 1);
    }
}

void melee_draw_world_line(int x1, int y1, int x2, int y2, int color)
{
    int sx, w, sy, ex, h, ey;

    if (dat_0c1978 && color != 0) {
        w = x2 - x1;
        h = y2 - y1;
        sx = (melee_world_to_screen_x(x1) >> 16) * 0x1C8 / dat_0c198c + 0x5C;
        sy = (melee_world_to_screen_y(y1) >> 16) * 0x1C8 / dat_0c198c + 0x18;
        ex = sx + (w >> 16) * 0x1C8 / dat_0c198c;
        ey = sy + (h >> 16) * 0x1C8 / dat_0c198c;
        set_color(abs(color));
        draw_line(sx, sy, ex, ey);
        if (color >= 0) {
            draw_line(sx + 1, sy, ex + 1, ey);
            draw_line(sx, sy + 1, ex, ey + 1);
            draw_line(sx + 1, sy, ex + 1, ey + 1);
        }
    }
}
