/* Text output: fonts, colours, position, cursor (the module at SC3.EXE 0x68150-0x68F10). */
#ifndef FONT_H
#define FONT_H

#pragma pack(1)
struct font {               /* one slot of the font cache, 0x1B bytes */
    short       lru;        /* +0x00: loads since the last use */
    char        f2;         /* +0x02 */
    char        lang;       /* +0x03: graphics_mode when loaded */
    signed char id;         /* +0x04: font number, -2 = empty slot, -1 = built-in */
    char        f5;         /* +0x05..+0x0E: the file header */
    signed char f6;         /* +0x06: > 1 - the file has a palette */
    signed char row_bytes;  /* +0x07: bytes per glyph row */
    unsigned char first;    /* +0x08: first character */
    unsigned char last;     /* +0x09: last character */
    signed char height;     /* +0x0A */
    signed char leading;    /* +0x0B */
    signed char width;      /* +0x0C: < 0 - widths come from the table */
    signed char gap;        /* +0x0D: < 0 - proportional font with kerning */
    char        fe;         /* +0x0E */
    signed char **widths;   /* +0x0F */
    signed char **kern;     /* +0x13: high/low nibble - left/right bearing */
    unsigned char **bitmap; /* +0x17 */
};
#pragma pack()

extern struct font  font_cache[2];
extern struct font *cur_font;
extern int text_x, text_y;
extern int text_color, text_bg, outline_color;
extern int tab_width;
extern int cursor_visible, cursor_w, cursor_h, cursor_half_w, cursor_half_h;
extern char graphics_mode;
extern unsigned char palette_lut[768];
extern int palette_dirty;
extern short screen_pitch;

unsigned char *text_get(unsigned char *id);
struct font *load_font(int n);
void draw_glyph(int c);
void draw_text(unsigned char *s);
void font_cache_free_slot(struct font *f);
void text_cursor_invert(void);
void xor_rect(int x, int y, int w, int h, int color);
int  char_width(unsigned c);
int  font_line_height(void);
void font_cache_free_all(void);
struct font *font_cache_lru_slot(void);

int  open_asset_file(int kind, int n);
int  file_getc(int fh);
int  file_read(int fh, void *buf, unsigned n);
void file_close(int fh);
void seek_asset(int fh, unsigned pos);
void **mem_alloc(unsigned size);
void mem_free(void *handle);
void mem_set_owner(void *handle, int flags);
void set_color(short c);
void fill_rect_engine(short x0, short y0, short x1, short y1, unsigned mode);
unsigned char *get_pixel_addr(short x, short y);
void mark_dirty_rows(short y0, short y1);

#endif
