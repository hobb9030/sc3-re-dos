/* Rectangles, SC3.EXE 0x62FC0-0x62FEF: fill_rect, with int parameters (short parameters
   reorder the argument evaluation). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

extern int graphics_mode;
extern int palette_black;               /* palette is all black (faded out) */
extern unsigned char *(*palette_filter)(unsigned char *pal, int first, int last);
extern int box_face, box_light, box_depth, box_shadow, box_shade;
extern int palette_fade_step;
extern unsigned char palette_lut[768];
extern short screen_pitch;
extern int text_bg;
extern char dat_0abcc0[];

void reset_palette_fade_queue(void);
void exit_game(int code);
void set_video_mode(short mode);
void set_clip_rect(short x1, short y1, short x2, short y2);
void set_color(short c);
void disable_drawing(void);
void sub_078740(void);
void build_palette_mix_tables(unsigned char *pal);
void mark_dirty_rows(short y1, short y2);
void scroll_rect(short x1, short y1, short x2, short y2, short dx, short dy);
int fill_rect_engine(short x1, short y1, short x2, short y2, short flags);
unsigned char *get_pixel_addr(short x, short y);
void move_to(short x, short y);
void line_to(short x, short y);
void draw_line(short x1, short y1, short x2, short y2);
void put_pixel(short x, short y, short c);

void fill_rect(int mode, int x1, int y1, int x2, int y2)
{
    fill_rect_engine(x1, y1, x2, y2, mode);
}
