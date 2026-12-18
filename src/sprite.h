/* Pictures and sprites, the module at SC3.EXE 0x63880-0x647EE: sprite.c,
   sprload.c, sprdraw.c and the drafts wip/sprfree.c, wip/sprseq.c. */
#ifndef SPRITE_H
#define SPRITE_H

#include <stdlib.h>
#include <string.h>
#include "surface.h"

#pragma pack(1)
struct sprite {                 /* 0x1E bytes */
    unsigned short magic;       /* +0x00: SPRITE_MAGIC */
    unsigned id;                /* +0x02: picture */
    unsigned char used;         /* +0x06: number of frames, 0 = empty */
    unsigned char cur;          /* +0x07: next frame to draw */
    struct surface *frames;     /* +0x08: &surf or an allocated array */
    struct surface surf;        /* +0x0C */
    unsigned char mode;         /* +0x1D: blit mode */
};

struct rect {
    short x, y, w, h;
};

struct picture_pack {           /* 0x10 bytes */
    short age;                  /* +0x00: opens since the last use */
    int id;                     /* +0x02: asset number, -1 = free */
    int file;                   /* +0x06 */
    unsigned short count;       /* +0x0A: pictures */
    struct picture_entry **index;   /* +0x0C */
};

struct picture_entry {          /* 0x14 bytes, the index of a pack */
    unsigned offset;            /* +0x00 */
    unsigned size;              /* +0x04 */
    unsigned char mode;         /* +0x08 */
    char has_palette;           /* +0x09 */
    short x, y;                 /* +0x0A */
    short w, h;                 /* +0x0E */
    short f12;
};

struct palette_range {
    short first, count;
};

struct fade_slot {              /* 0x10 bytes */
    int f0;
    char from, to;              /* +0x04 */
    int fn;                     /* +0x06 */
    char next_from, next_to;    /* +0x0A */
    int next;                   /* +0x0C */
};
#pragma pack()

#define SPRITE_MAGIC 0xA712

extern int picture_file;
extern int palette_dirty;
extern short draw_x, draw_y;
extern short draw_saved_x, draw_saved_y;
extern int sprite_keep_packed;
extern int palette_black;
extern int palette_fade_step;
extern unsigned char palette_lut[768];
extern struct picture_pack picture_packs[3];
extern struct picture_pack *picture_pack;
extern struct palette_range picture_palette;
extern struct picture_entry picture_header;
extern unsigned char palette_shown[768];
extern struct fade_slot palette_fade_queue[4];
extern char dat_0abce8[];               /* "MODE" */
extern char dat_0abcf0[];               /* "CYCLE" */

int  ini_get_fallback(char *key, int index, char *out, int outmax);
void init_mouse(void);
void palette_fade_timer_start(void);
void init_text_system(void);
void text_contexts_reset(void);
void text_contexts_close(int clear);
void font_cache_free_all(void);
void set_graphics_mode(int mode);
void restore_text_mode(void);
int  open_asset_file(int kind, int n);
void read_handle(int fh, void *buf, int n);
int  file_read(int fh, void *buf, unsigned n);
void file_close(int fh);
void seek_asset(int fh, unsigned pos);
void *mem_alloc(unsigned size);
void mem_free(void *handle);
void mem_set_owner(void *handle, int flags);
void ptr_set_owner(void *p, int flags);
void set_palette(unsigned char *pal);
void fade_in_palette(unsigned char *pal, short steps);
void text_context_get_origin(int ctx, int *x, int *y);
void release_surface_pixels(struct surface *s);
struct sprite *get_cached_picture(unsigned id, unsigned flag);
void init_surface(struct surface *s, void *pixels, short x, short y, short w, short h, unsigned size);
struct surface *decompress_surface(struct surface *s, short flag);
short create_surface(struct surface *s, short x, short y, short w, short h);
void draw_begin_rect(short x1, short y1, short x2, short y2);
void blit_raw(short x1, short y1, short x2, short y2, struct surface *s, short sx, short sy);
void draw_end(void);
void blit_engine(int mode, struct surface *src, short x1, short y1, short x2, short y2,
                 struct surface *dst, short dx, short dy);
void blit_clipped(int mode, struct surface *s, short sx, short sy, short x1, short y1, short x2, short y2);

void init_graphics(short mode);
void graphics_close(int restore);
struct sprite sprite_init(void);
void sprite_free(struct sprite *s);
int  load_sprite(struct sprite *s, unsigned id);
void sprite_blit_into(struct sprite *dst, struct sprite *src);
struct surface *next_sprite_frame(struct sprite *s);
void set_sprite_xy(struct sprite *s, short x, short y);
void draw_sprite(struct sprite *s);
int  capture_rect(struct sprite *s, int x1, int y1, int x2, int y2);

#endif
