/* Drafts of the drawing module (draw.c), not matching yet:
   draw_line (0x6D3B0) and fill_rect_engine (0x6DC60): the logic is complete, stack
   slots and register choice differ widely (fill_rect_engine: 0x38 bytes of
   temporaries). Both behave like the original (Tools/rebuild/equiv.py). 
   fill_rect_engine (rewrite round wave 4, 24.11): 217 -> 163 by permute.py: `unsigned short
   t, w, h` and `h = y2 - y1; h += 1;` (equiv.py: equivalent, w/h are >= 1 there). Left: the
   push-slots of x1/y1/y2 (original x1 [esp+2Ch], y1 [30h], y2 [34h]) and the CSE temps of
   the corner put_pixel arguments. */
#include "../draw.h"

int draw_line(short x1, short y1, short x2, short y2)
{
    int dx, dy, xstep, ystep, i, n2, ax, ay;
    short t, n, err, step;
    unsigned char *p;

    line_y = y2;
    dx = x2 - x1;
    line_x = x2;
    dy = y2 - y1;
    if (draw_mode == 0) {
        if (dx == 0) {
            if (x1 < clip_left || x1 > clip_right)
                return 0;
            if (y1 > y2) {
                t = y1;
                y1 = y2;
                y2 = t;
            }
            if (y1 < clip_top) {
                if (clip_top > y2)
                    return 0;
                y1 = clip_top;
            }
            if (y2 > clip_bottom) {
                if (clip_bottom < y1)
                    return 0;
                y2 = clip_bottom;
            }
            n = y2 - y1 + 1;
            p = get_pixel_addr(x1, y1);
            while (n-- > 0) {
                *p = draw_color;
                p += screen_pitch;
            }
            return 0;
        }
        if (dy == 0) {
            if (y1 < clip_top || y1 > clip_bottom)
                return 0;
            if (x2 < x1) {
                t = x1;
                x1 = x2;
                x2 = t;
            }
            if (x1 < clip_left) {
                if (x2 < clip_left)
                    return 0;
                x1 = clip_left;
            }
            if (x2 > clip_right) {
                if (clip_right < x1)
                    return 0;
                x2 = clip_right;
            }
            memset(get_pixel_addr(x1, y1), draw_color, x2 - x1 + 1);
            return 0;
        }
        if (abs(dx) == abs(dy)) {
            if (x2 < x1) {
                t = x1;
                x1 = x2;
                x2 = t;
                t = y1;
                y1 = y2;
                y2 = t;
            }
            if (x1 < clip_left) {
                if (x2 < clip_left)
                    return 0;
                if (y1 < y2)
                    y1 += clip_left - x1;
                else
                    y1 -= clip_left - x1;
                x1 = clip_left;
            }
            if (x2 > clip_right) {
                if (x1 > clip_right)
                    return 0;
                if (y1 < y2)
                    y2 -= x2 - clip_right;
                else
                    y2 += x2 - clip_right;
                x2 = clip_right;
            }
            if (y1 < y2) {
                if (y1 < clip_top) {
                    if (clip_top > y2)
                        return 0;
                    x1 += clip_top - y1;
                    y1 = clip_top;
                }
                if (y2 > clip_bottom) {
                    if (clip_bottom < y1)
                        return 0;
                    x2 -= y2 - clip_bottom;
                }
                step = screen_pitch + 1;
            } else {
                if (y2 < clip_top) {
                    if (y1 < clip_top)
                        return 0;
                    x2 -= clip_top - y2;
                    y2 = clip_top;
                }
                if (y1 > clip_bottom) {
                    if (clip_bottom < y2)
                        return 0;
                    x1 += y1 - clip_bottom;
                    y1 = clip_bottom;
                }
                step = 1 - screen_pitch;
            }
            n = x2 - x1 + 1;
            p = get_pixel_addr(x1, y1);
            while (n-- > 0) {
                *p = draw_color;
                p += step;
            }
            return 0;
        }
    }
    if (dx == 0 && dy == 0) {
        put_pixel(x1, y1, draw_color);
        return 0;
    }
    if (x1 < clip_left && x2 < clip_left)
        return 0;
    if (x1 > clip_right && x2 > clip_right)
        return 0;
    if (x1 < clip_left) {
        y1 += (clip_left - x1) * dy / dx;
        x1 = clip_left;
    } else if (x1 > clip_right) {
        y1 -= (x1 - clip_right) * dy / dx;
        x1 = clip_right;
    }
    if (x2 < clip_left) {
        y2 += (clip_left - x2) * dy / dx;
        x2 = clip_left;
    } else if (x2 > clip_right) {
        y2 -= (x2 - clip_right) * dy / dx;
        x2 = clip_right;
    }
    if (y1 < clip_top && clip_top > y2)
        return 0;
    if (y1 > clip_bottom && clip_bottom < y2)
        return 0;
    if (y1 < clip_top) {
        x1 += (clip_top - y1) * dx / dy;
        if (x1 <= clip_left)
            x1 = clip_left;
        if (x1 >= clip_right)
            x1 = clip_right;
        y1 = clip_top;
    } else if (y1 > clip_bottom) {
        x1 -= (y1 - clip_bottom) * dx / dy;
        if (x1 <= clip_left)
            x1 = clip_left;
        if (x1 >= clip_right)
            x1 = clip_right;
        y1 = clip_bottom;
    }
    if (y2 < clip_top) {
        x2 += (clip_top - y2) * dx / dy;
        if (x2 <= clip_left)
            x2 = clip_left;
        if (x2 >= clip_right)
            x2 = clip_right;
        y2 = clip_top;
    } else if (y2 > clip_bottom) {
        x2 -= (y2 - clip_bottom) * dx / dy;
        if (x2 <= clip_left)
            x2 = clip_left;
        if (x2 >= clip_right)
            x2 = clip_right;
        y2 = clip_bottom;
    }
    dx = x2 - x1;
    dy = y2 - y1;
    if (dy < 0) {
        ystep = -screen_pitch;
        dy = -dy;
    } else {
        ystep = screen_pitch;
    }
    if (dx < 0) {
        xstep = -1;
        dx = -dx;
    } else {
        xstep = 1;
    }
    if (draw_mode == 0) {
        p = get_pixel_addr(x1, y1);
        err = 0;
        if (dx > dy) {
            n = dx + 1;
            if ((short)xstep > 0) {
                if ((short)ystep > 0) {
                    while (n-- != 0) {
                        *p++ = draw_color;
                        err += dy;
                        if (err > dx) {
                            p += screen_pitch;
                            err -= dx;
                        }
                    }
                } else {
                    while (n-- != 0) {
                        *p++ = draw_color;
                        err += dy;
                        if (err > dx) {
                            p -= screen_pitch;
                            err -= dx;
                        }
                    }
                }
            } else {
                if ((short)ystep > 0) {
                    while (n-- != 0) {
                        *p-- = draw_color;
                        err += dy;
                        if (err > dx) {
                            p += screen_pitch;
                            err -= dx;
                        }
                    }
                } else {
                    while (n-- != 0) {
                        *p-- = draw_color;
                        err += dy;
                        if (err > dx) {
                            p -= screen_pitch;
                            err -= dx;
                        }
                    }
                }
            }
        } else {
            n = dy + 1;
            if ((short)xstep > 0) {
                if ((short)ystep > 0) {
                    while (n-- != 0) {
                        *p = draw_color;
                        p += screen_pitch;
                        err += dx;
                        if (err > 0) {
                            p++;
                            err -= dy;
                        }
                    }
                } else {
                    while (n-- != 0) {
                        *p = draw_color;
                        p -= screen_pitch;
                        err += dx;
                        if (err > 0) {
                            p++;
                            err -= dy;
                        }
                    }
                }
            } else {
                if ((short)ystep > 0) {
                    while (n-- != 0) {
                        *p = draw_color;
                        p += screen_pitch;
                        err += dx;
                        if (err > 0) {
                            p--;
                            err -= dy;
                        }
                    }
                } else {
                    while (n-- != 0) {
                        *p = draw_color;
                        p -= screen_pitch;
                        err += dx;
                        if (err > 0) {
                            p--;
                            err -= dy;
                        }
                    }
                }
            }
        }
    } else {
        dx = x2 - x1;
        dy = y2 - y1;
        n2 = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
        for (i = 0; i <= n2; i++) {
            ax = i * dx + n2 / 2;
            ay = i * dy + n2 / 2;
            put_pixel_noclip(x1 + ax / n2, y1 + ay / n2, draw_color);
        }
    }
    mark_dirty_rows(y1, y2);
    return 0;
}

int fill_rect_engine(short x1, short y1, short x2, short y2, short flags)
{
    unsigned short t, w, h;
    unsigned char *p;

    if (x2 < x1) {
        t = x1;
        x1 = x2;
        x2 = t;
    }
    if (y1 > y2) {
        t = y1;
        y1 = y2;
        y2 = t;
    }
    if ((flags & (short)4) && x2 - x1 > draw_corner * 2 && y2 - y1 > draw_corner * 2) {
        draw_line(x1 + draw_corner, y1, x2 - draw_corner, y1);
        draw_line(x1 + draw_corner, y2, x2 - draw_corner, y2);
        draw_line(x1, y1 + draw_corner, x1, y2 - draw_corner);
        draw_line(x2, y1 + draw_corner, x2, y2 - draw_corner);
        put_pixel(x1 + 1, y1 + 4, draw_color);
        put_pixel(x1 + 1, y1 + 3, draw_color);
        put_pixel(x1 + 2, y1 + 2, draw_color);
        put_pixel(x1 + 3, y1 + 1, draw_color);
        put_pixel(x1 + 4, y1 + 1, draw_color);
        put_pixel(x1 + 1, y2 - 4, draw_color);
        put_pixel(x1 + 1, y2 - 3, draw_color);
        put_pixel(x1 + 2, y2 - 2, draw_color);
        put_pixel(x1 + 3, y2 - 1, draw_color);
        put_pixel(x1 + 4, y2 - 1, draw_color);
        put_pixel(x2 - 1, y1 + 4, draw_color);
        put_pixel(x2 - 1, y1 + 3, draw_color);
        put_pixel(x2 - 2, y1 + 2, draw_color);
        put_pixel(x2 - 3, y1 + 1, draw_color);
        put_pixel(x2 - 4, y1 + 1, draw_color);
        put_pixel(x2 - 1, y2 - 4, draw_color);
        put_pixel(x2 - 1, y2 - 3, draw_color);
        put_pixel(x2 - 2, y2 - 2, draw_color);
        put_pixel(x2 - 3, y2 - 1, draw_color);
        put_pixel(x2 - 4, y2 - 1, draw_color);
    } else if (flags & (short)1) {
        draw_line(x1, y1, x2, y1);
        if (y1 < y2) {
            draw_line(x1, y2, x2, y2);
            if (y2 - y1 > 1) {
                draw_line(x1, y1, x1, y2);
                draw_line(x2, y1, x2, y2);
            }
        }
    } else if (draw_mode == 0 && x1 == 0 && x2 == 639 && y1 >= 0 && y2 <= 479) {
        memset(get_pixel_addr(0, y1), draw_color, (y2 - y1 + 1) * screen_pitch);
    } else {
        if (x1 < clip_left) {
            if (x2 < clip_left)
                return 0;
            x1 = clip_left;
        }
        if (y1 < clip_top) {
            if (clip_top > y2)
                return 0;
            y1 = clip_top;
        }
        if (x2 > clip_right) {
            if (x1 > clip_right)
                return 0;
            x2 = clip_right;
        }
        if (y2 > clip_bottom) {
            if (clip_bottom < y1)
                return 0;
            y2 = clip_bottom;
        }
        w = x2 - x1 + 1;
        h = y2 - y1; h += 1;
        p = get_pixel_addr(x1, y1);
        switch (draw_mode) {
        case 0:
            while (h-- > 0) {
                memset(p, draw_color, w);
                p += screen_pitch;
            }
            break;
        case 3:
            while (h-- > 0) {
                memxor(p, draw_color, w);
                p += screen_pitch;
            }
            break;
        }
    }
    mark_dirty_rows(y1, y2);
    return 0;
}
