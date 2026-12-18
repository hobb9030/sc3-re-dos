/* Video module, SC3.EXE 0x6BDC0-0x6D375: video.c, vidpres.c, vidsurf.c,
   vidblit.c and the drafts in wip/vidwip.c. */
#ifndef VIDEO_H
#define VIDEO_H

#include <dos.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "surface.h"

extern struct surface screen_surface;
extern unsigned char transparent_color;
extern char cursor_shown[2];
extern struct surface *cursor_src[2];
extern struct surface cursor_save[2];
extern short cursor_top[2];
extern short cursor_bottom[2];
extern int video_bank;
extern struct surface unpack_surface;
extern unsigned short video_mode;
extern short screen_pitch;
extern short draw_busy;
extern short dat_0dc2fe, dat_0dc300;
extern unsigned char row_bank[480];
extern unsigned short row_offset[480];
extern struct surface *draw_surface;
extern short dirty_bottom, dirty_top;
extern short clip_top, clip_bottom, clip_left, clip_right;
extern unsigned char palette_lut[768];
extern char dat_0acae8[], dat_0acb30[], dat_0acc40[];

void free_mix_table(void);
void sub_07cfe8(void);
#pragma aux sub_07cfe8 modify [eax ebx ecx edx];
void sub_07cf80(void);
#pragma aux sub_07cf80 modify [eax ebx ecx edx];
void clear_palette(void);
void sub_06e910(int n);
void set_vga_mode_b7(void);
void set_vga_mode_b8(void);
void set_vga_mode_b9(void);
int  vesa_set_mode(int mode);
void vesa_set_bank(int bank);
void exit_game(int code);
void copy_page_to_screen_mode8(unsigned char *page, unsigned short *offs, unsigned char *banks);
void copy_page_to_screen_b7(unsigned char *page);
void copy_page_to_screen_b8(unsigned char *page);
void copy_page_to_screen_b9(unsigned char *page, unsigned short *offs, unsigned char *banks);
void copy_page_to_vesa(unsigned char *page, unsigned short *offs, unsigned char *banks);
void copy_page_to_vesa_cursor(unsigned char *page, unsigned short *offs, unsigned char *banks);
void *mem_alloc(unsigned size);
void mem_free(void *handle);
void mem_set_owner(void *handle, int flags);
void mem_lock(void *handle);
void mem_unlock(void *handle);
short lz_huff_decompress_chunked(unsigned size, unsigned n, void *dst, void *src);
#pragma aux lz_huff_decompress_chunked parm routine [];
unsigned char get_color(void);

void video_shutdown_hook(void);
void bind_primary_surface(void);
int  set_video_bank(int bank);
void mark_dirty_rows(short y1, short y2);
void expand_page_to_24bit(unsigned char *page, unsigned short *offs, unsigned char *banks);
void cursor_set(int i, struct surface *s);
void cursor_hide(int i);
short create_surface(struct surface *s, short x, short y, short w, short h);
short init_surface(struct surface *s, unsigned char **pixels, short x, short y, short w, short h, unsigned size);
int  release_surface_pixels(struct surface *s);
int  fill_surface(struct surface *s, short color);
int  blit_engine(short mode, struct surface *src, short sx1, short sy1, short sx2, short sy2,
                 struct surface *dst, short dx, short dy);
void blit_surface_raw(int mode, struct surface *src, struct surface *dst);
void present_screen(void);
void present_screen_cursor(void);
int  scroll_rect(short x1, short y1, short x2, short y2, short dx, short dy);
int  blit_raw(short x1, short y1, short x2, short y2, struct surface *dst, short dx, short dy);
int  blit_clipped(short mode, struct surface *src, short sx, short sy, short x1, short y1, short x2, short y2);
struct surface *decompress_surface(struct surface *s, short in_place);

#endif
