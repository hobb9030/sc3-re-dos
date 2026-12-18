/* Drawing primitives, SC3.EXE 0x6D380-0x6E37E: draw.c, drawpix.c and the
   draft wip/drawwip.c. */
#ifndef DRAW_H
#define DRAW_H

#include <stdlib.h>
#include <string.h>

extern short line_x, line_y;
extern short draw_mode;
extern short draw_color;
extern short draw_corner;
extern unsigned char *draw_undo;
extern short draw_undo_pos;
extern short screen_pitch;
extern short clip_top, clip_bottom, clip_left, clip_right;

unsigned char *get_pixel_addr(short x, short y);
void mark_dirty_rows(short y1, short y2);
void memxor(unsigned char *p, int c, int n);

int draw_line(short x1, short y1, short x2, short y2);
int fill_rect_engine(short x1, short y1, short x2, short y2, short flags);
int move_to(short x, short y);
int line_to(short x, short y);
int put_pixel(short x, short y, short c);
int put_pixel_noclip(short x, short y, short c);

#endif
