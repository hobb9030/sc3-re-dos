/* Q movie player, SC3.EXE 0x602A0-0x616D3. A Q file is a 0x1A-byte header
   and a stream of chunks (type, size, data). Frames are decoded by the
   assembler cell decoder q_frame_decode into 4x4 cells of the screen. */
#include <stdlib.h>
#include <string.h>
#include <conio.h>

#pragma pack(1)
struct q_chunk {
    unsigned short type;
    unsigned long size;
};

struct q_header {
    unsigned short magic;       /* +0x00: 0x6839 */
    unsigned short f2;
    unsigned short w;           /* +0x04: width in cells */
    unsigned short h;           /* +0x06: height in cells */
    unsigned char cell_w;       /* +0x08 */
    unsigned char cell_h;       /* +0x09 */
    unsigned short fa;
    unsigned long loop;         /* +0x0C: file offset to loop to */
    unsigned char fps;          /* +0x10 */
    unsigned char f11;
    unsigned short block;       /* +0x12: 0x8000 = stored in 32 KB blocks */
    unsigned short f14;
    unsigned short blocks;      /* +0x16 */
    unsigned short f18;
};

struct q_res {
    int f0, f4;
    unsigned char **data;       /* +0x08 */
};
#pragma pack()

enum {
    Q_SOUND, Q_PALETTE, Q_FRAME2, Q_FRAME3, Q_FRAME4, Q_PATTERNS, Q_CELLS,
    Q_NODECODE, Q_SOUND_OPEN, Q_FRAME9, Q_BLOCK, Q_FRAME11, Q_SUBFRAME,
    Q_END = 0xFFFF
};

/* initialized data */
extern int q_file;                  /* 0xDBC7C */
extern char q_in_memory;            /* 0xDBC80 */
extern int q_read_offset;           /* 0xDBC84 */
extern char q_subframe;             /* 0xDBC88 */
extern int q_sound_chunks;          /* 0xDBC8C */
extern int q_audio_lag;             /* 0xDBC90 */
extern char q_audio_sync;           /* 0xDBC94 */
extern char q_frame_ready;          /* 0xDBC95 */
extern char q_skip_frame;           /* 0xDBC96 */
extern unsigned char *q_data;       /* 0xDBC98 */
extern unsigned char *q_background; /* 0xDBC9C */
extern unsigned char *q_palette;    /* 0xDBCA0 */
extern int q_voice;                 /* 0xDBCA4 */
extern int q_frame_ticks;           /* 0xDBCA8 */
extern int q_lag;                   /* 0xDBCAC */
extern int q_wait_ticks;            /* 0xDBCB0 */
/* bss */
extern unsigned short q_rect[4];    /* 0xFA210 */
extern unsigned char q_block[0x8000];
extern unsigned char q_patterns[0x100];
extern unsigned char *q_cells[];    /* 0x102318 */
extern unsigned long q_dec_a;       /* 0x114F18 */
extern unsigned long q_dec_b;
extern int q_palette_dirty;
extern unsigned char *q_ptr;
extern unsigned char **q_prev_cells;
extern unsigned char *q_screen;
extern int q_frames_shown;
extern int q_frame_no;
extern struct q_chunk q_chunk;      /* 0x114F38 */
extern struct q_chunk q_next;       /* 0x114F40 */
extern struct q_header q_header;    /* 0x114F48 */
extern short q_bottom, q_top, q_left;
extern unsigned short q_pattern_count;

/* entries of the cell decoder (assembler) */
extern void *dat_0dc928, *dat_0dc948, *dat_0dc968, *dat_0dc988, *dat_0dc9a8, *dat_0dc9c8, *dat_0dc9e8;
void q_frame_decode(unsigned char *data, unsigned char *cell);
void q_rle_case0(void);
#define Q_DEC_0762C0 ((char *)q_frame_decode + 0x460)
#define Q_DEC_076590 ((char *)q_frame_decode + 0x730)
#define Q_DEC_076860 ((char *)q_frame_decode + 0xA00)
#define Q_DEC_076F30 ((char *)q_rle_case0 + 0x530)
#define Q_DEC_077180 ((char *)q_rle_case0 + 0x780)
#define Q_DEC_0773A0 ((char *)q_rle_case0 + 0x9A0)
#define Q_DEC_077830 ((char *)q_rle_case0 + 0xE30)
#define Q_DEC_SKIP   ((char *)q_rle_case0 + 0xF10)  /* 0x77910 */

extern char dat_0abbf8[], dat_0abc04[];

int  open_handle(char *name, char *mode);
void handle_set_buffer(int fh, unsigned size);
int  read_handle(int fh, void *buf, int n);
void close_handle(int fh);
void seek_handle(int fh, long pos, int how);
int  ini_get_fallback(char *key, int def, char *section, int f);
void video_init(void);
unsigned char *get_pixel_addr(short x, short y);
void mark_dirty_rows(short y1, short y2);
void present_screen_cursor(void);
int  get_ticks(void);
char voice_enabled(void);
int  voice_stream_open(void *data, int *a, int *b);
void voice_stream_feed(int h, void *data, unsigned long n);
void sample_stop_release(int h);
void mem_lock(unsigned char **h);

void q_movie_close(void);
void q_frame_commit(void);
void set_viewport(int x, int y);

void q_cell_table_build(unsigned char **cells, unsigned char *screen)
{
    int y, x, i;

    i = 0;
    for (y = 0; y < q_header.h; y++)
        for (x = 0; x < q_header.w; x++)
            cells[i++] = screen + x * 4 + y * 0xA00;
}

unsigned char *q_movie_init(int x, int y, unsigned char *palette)
{
    if (q_data == 0 && palette != 0) {
        q_palette = palette;
        q_data = malloc(0x12C06);
        if (q_data != 0) {
            video_init();
            set_viewport(x, y);
            memset(q_palette, 0, 0x300);
            switch (ini_get_fallback(dat_0abbf8, 1, 0, 0)) {
            case -1:
            case 0:
                q_audio_sync = 0;
                q_audio_lag = 0;
                break;
            default:
            case 1:
                q_audio_sync = 1;
                q_audio_lag = 0;
                break;
            case 2:
                q_audio_sync = 0;
                q_audio_lag = 1;
                break;
            case 3:
                q_audio_sync = 1;
                q_audio_lag = 1;
                break;
            }
        }
    }
    return q_screen;
}

void set_viewport(int x, int y)
{
    q_screen = get_pixel_addr(x, y);
    q_top = y;
    q_left = x;
    q_bottom = y + 0x1DF;
}

int q_movie_open(char *name, unsigned bufsize)
{

    if (q_data == 0)
        return 0;
    q_movie_close();
    q_file = open_handle(name, dat_0abc04);
    if (q_file == 0)
        return 0;
    if (bufsize)
        handle_set_buffer(q_file, bufsize);
    else
        handle_set_buffer(q_file, 0x2000);
    if (read_handle(q_file, &q_header, 0x1A) != 0x1A) {
        close_handle(q_file);
        q_file = 0;
        return 0;
    }
    if (q_header.magic != 0x6839) {
        close_handle(q_file);
        q_file = 0;
        return 0;
    }
    if (q_header.fps == 0)
        q_header.fps = 5;
    if (bufsize == 0 && q_header.blocks != 0 && q_header.block == 0x8000) {
        q_in_memory = 1;
        if (read_handle(q_file, q_block, 0x8000 - 0x1A) != 0x8000 - 0x1A) {
            close_handle(q_file);
            q_file = 0;
            return 0;
        }
        q_ptr = q_block + sizeof(struct q_chunk);
        q_next = *(struct q_chunk *)q_block;
    } else {
        q_in_memory = 0;
        if (read_handle(q_file, &q_next, sizeof(struct q_chunk)) != sizeof(struct q_chunk)) {
            close_handle(q_file);
            q_file = 0;
            return 0;
        }
    }
    q_bottom = q_header.h * q_header.cell_h + q_top - 1;
    q_voice = 0;
    q_sound_chunks = 0;
    if (q_bottom >= 0x1E0) {
        q_top -= q_bottom - 0x1DF;
        q_bottom = 0x1DF;
        q_screen = get_pixel_addr(q_left, q_top);
    }
    q_rect[1] = 0;
    q_rect[2] = q_header.w - 1;
    q_rect[3] = q_header.h;
    q_rect[0] = 0;
    q_palette_dirty = 0;
    q_frames_shown = 0;
    q_frame_no = 0;
    q_pattern_count = 0;
    q_dec_b = (((q_rect[2] << 8) + 0xFF) << 16) + q_header.w - q_rect[2] - 1;
    q_dec_a = ((q_rect[3] + (q_rect[2] << 8)) << 16)
        + q_rect[1] * q_header.w + q_rect[0];
    dat_0dc928 = Q_DEC_0762C0;
    dat_0dc948 = Q_DEC_077180;
    dat_0dc968 = Q_DEC_077830;
    dat_0dc988 = Q_DEC_076590;
    dat_0dc9a8 = Q_DEC_076860;
    dat_0dc9c8 = Q_DEC_076F30;
    dat_0dc9e8 = Q_DEC_0773A0;
    q_cell_table_build(q_cells, q_screen);
    return 1;
}

void q_set_background(struct q_res *r)
{
    mem_lock(r->data);
    q_background = *r->data;
}

void q_movie_render_frame(void)
{
    int a, b, n;

    if (q_file == 0)
        return;
    q_frames_shown = q_frame_no;
    if (q_in_memory) {
        for (;;) {
            q_chunk = q_next;
            switch (q_chunk.type) {
            case Q_NODECODE:
                dat_0dc928 = Q_DEC_SKIP;
                dat_0dc948 = Q_DEC_SKIP;
                dat_0dc968 = Q_DEC_SKIP;
                dat_0dc988 = Q_DEC_SKIP;
                dat_0dc9a8 = Q_DEC_SKIP;
                dat_0dc9c8 = Q_DEC_SKIP;
                dat_0dc9e8 = Q_DEC_SKIP;
                q_next = *(struct q_chunk *)q_ptr;
                q_ptr += sizeof(struct q_chunk);
                break;
            case Q_PALETTE:
                q_palette_dirty = 1;
                memcpy(q_palette, q_ptr, q_chunk.size);
                q_ptr += q_chunk.size;
                q_next = *(struct q_chunk *)q_ptr;
                q_ptr += sizeof(struct q_chunk);
                break;
            case Q_PATTERNS:
                q_pattern_count = q_chunk.size >> 1;
                memcpy(q_patterns, q_ptr, q_chunk.size);
                q_ptr += q_chunk.size;
                q_next = *(struct q_chunk *)q_ptr;
                q_ptr += sizeof(struct q_chunk);
                break;
            case Q_SOUND_OPEN:
                if (q_chunk.size != 0 && voice_enabled())
                    q_voice = voice_stream_open(q_ptr, &a, &b);
                q_ptr += q_chunk.size;
                q_next = *(struct q_chunk *)q_ptr;
                q_ptr += sizeof(struct q_chunk);
                break;
            case Q_SOUND:
                if (q_voice != 0 && ++q_sound_chunks > q_audio_lag)
                    voice_stream_feed(q_voice, q_ptr, q_chunk.size);
                q_ptr += q_chunk.size;
                q_next = *(struct q_chunk *)q_ptr;
                q_ptr += sizeof(struct q_chunk);
                break;
            case Q_FRAME11:
                dat_0dc928 = Q_DEC_SKIP;
                dat_0dc948 = Q_DEC_SKIP;
                dat_0dc968 = Q_DEC_SKIP;
                dat_0dc988 = Q_DEC_SKIP;
                dat_0dc9a8 = Q_DEC_SKIP;
                dat_0dc9c8 = Q_DEC_SKIP;
                dat_0dc9e8 = Q_DEC_SKIP;
                /* fall through */
            case Q_FRAME2:
            case Q_FRAME3:
            case Q_FRAME4:
            case Q_FRAME9:
                if (q_chunk.type == Q_FRAME3 || q_chunk.type == Q_FRAME4) {
                    memcpy(q_data, q_ptr, q_chunk.size);
                    q_ptr += q_chunk.size;
                    memcpy(q_rect, q_ptr, sizeof(q_rect));
                    q_ptr += sizeof(q_rect);
                    q_next = *(struct q_chunk *)q_ptr;
                    q_ptr += sizeof(struct q_chunk);
                    q_dec_b = (((q_rect[2] << 8) + 0xFF) << 16) + q_header.w - q_rect[2] - 1;
                    q_dec_a = ((q_rect[3] + (q_rect[2] << 8)) << 16)
                        + q_rect[1] * q_header.w + q_rect[0];
                } else {
                    memcpy(q_data, q_ptr, q_chunk.size);
                    q_ptr += q_chunk.size;
                    q_next = *(struct q_chunk *)q_ptr;
                    q_ptr += sizeof(struct q_chunk);
                }
                if (!q_subframe) {
                    q_frame_ready = 0;
                    q_frame_no++;
                }
                if (q_chunk.type == Q_FRAME9) {
                    q_frame_commit();
                    q_skip_frame = 1;
                    q_frame_ready = 1;
                    break;
                }
                q_read_offset = q_subframe ? q_chunk.size : 0;
                q_subframe = 0;
                if (q_next.type == Q_SUBFRAME) {
                    q_frame_commit();
                    q_frame_ready = 1;
                    q_subframe = 1;
                    if (read_handle(q_file, &q_next, sizeof(struct q_chunk)) != sizeof(struct q_chunk))
                        goto fail;
                    break;
                }
                if (q_skip_frame && q_read_offset) {
                    q_skip_frame = 0;
                    break;
                }
                if (q_next.type == Q_BLOCK) {
                    n = read_handle(q_file, q_block, 0x8000);
                    q_ptr = q_block;
                    q_next = *(struct q_chunk *)q_ptr;
                    q_ptr += sizeof(struct q_chunk);
                    if (n != 0x8000 && q_next.type != Q_END)
                        goto fail;
                }
                if (q_next.type == Q_SUBFRAME)
                    break;
                if (q_next.type != Q_END)
                    return;
                /* fall through */
            case Q_END:
                seek_handle(q_file, 0x8000, 0);
                if (read_handle(q_file, q_block, 0x8000) != 0x8000)
                    goto fail;
                q_ptr = q_block;
                q_frame_no = 0;
                q_sound_chunks = 0;
                q_next = *(struct q_chunk *)q_ptr;
                q_ptr += sizeof(struct q_chunk);
                return;
            case Q_BLOCK:
                if (read_handle(q_file, q_block, 0x8000) != 0x8000)
                    goto fail;
                q_ptr = q_block;
                q_next = *(struct q_chunk *)q_ptr;
                q_ptr += sizeof(struct q_chunk);
                q_frame_no++;
                break;
            case Q_SUBFRAME:
                q_subframe = 1;
                if (read_handle(q_file, &q_next, sizeof(struct q_chunk)) != sizeof(struct q_chunk))
                    goto fail;
                break;
            default:
                q_next = *(struct q_chunk *)q_ptr;
                q_ptr += q_chunk.size;
                break;
            }
        }
    } else {
        for (;;) {
            q_chunk = q_next;
            if (q_frame_no == 0 && q_background != 0)
                memcpy(q_screen, q_background, q_header.w * q_header.cell_w * q_header.h * q_header.cell_h);
            switch (q_chunk.type) {
            case Q_NODECODE:
                dat_0dc928 = Q_DEC_SKIP;
                dat_0dc948 = Q_DEC_SKIP;
                dat_0dc968 = Q_DEC_SKIP;
                dat_0dc988 = Q_DEC_SKIP;
                dat_0dc9a8 = Q_DEC_SKIP;
                dat_0dc9c8 = Q_DEC_SKIP;
                dat_0dc9e8 = Q_DEC_SKIP;
                if (read_handle(q_file, &q_next, sizeof(struct q_chunk)) != sizeof(struct q_chunk))
                    goto fail;
                break;
            case Q_PALETTE:
                q_palette_dirty = 1;
                if (read_handle(q_file, q_palette, q_chunk.size) != q_chunk.size)
                    goto fail;
                if (read_handle(q_file, &q_next, sizeof(struct q_chunk)) != sizeof(struct q_chunk))
                    goto fail;
                break;
            case Q_PATTERNS:
                q_pattern_count = q_chunk.size >> 1;
                if (read_handle(q_file, q_patterns, q_chunk.size) != q_chunk.size)
                    goto fail;
                if (read_handle(q_file, &q_next, sizeof(struct q_chunk)) != sizeof(struct q_chunk))
                    goto fail;
                break;
            case Q_CELLS:
                if (q_prev_cells == 0)
                    q_prev_cells = malloc(q_header.w * q_header.h * 4);
                if (q_background)
                    q_cell_table_build(q_prev_cells, q_background);
                else
                    q_cell_table_build(q_prev_cells, q_screen);
                if (read_handle(q_file, &q_next, sizeof(struct q_chunk)) != sizeof(struct q_chunk))
                    goto fail;
                break;
            case Q_SOUND_OPEN:
                if (q_chunk.size != 0) {
                    if (read_handle(q_file, q_data, q_chunk.size) != q_chunk.size)
                        goto fail;
                }
                if (read_handle(q_file, &q_next, sizeof(struct q_chunk)) != sizeof(struct q_chunk))
                    goto fail;
                if (q_chunk.size != 0 && voice_enabled())
                    q_voice = voice_stream_open(q_data, &a, &b);
                break;
            case Q_SOUND:
                if (q_chunk.size != 0) {
                    if (read_handle(q_file, q_data, q_chunk.size) != q_chunk.size)
                        goto fail;
                }
                if (read_handle(q_file, &q_next, sizeof(struct q_chunk)) != sizeof(struct q_chunk))
                    goto fail;
                if (q_voice != 0)
                    voice_stream_feed(q_voice, q_data, q_chunk.size);
                break;
            case Q_FRAME11:
                dat_0dc928 = Q_DEC_SKIP;
                dat_0dc948 = Q_DEC_SKIP;
                dat_0dc968 = Q_DEC_SKIP;
                dat_0dc988 = Q_DEC_SKIP;
                dat_0dc9a8 = Q_DEC_SKIP;
                dat_0dc9c8 = Q_DEC_SKIP;
                dat_0dc9e8 = Q_DEC_SKIP;
                /* fall through */
            case Q_FRAME2:
            case Q_FRAME3:
            case Q_FRAME4:
            case Q_FRAME9:
                if (q_chunk.type == Q_FRAME3 || q_chunk.type == Q_FRAME4) {
                    if (read_handle(q_file, q_data + q_read_offset, q_chunk.size) != q_chunk.size)
                        goto fail;
                    if (read_handle(q_file, q_rect, sizeof(q_rect)) != sizeof(q_rect))
                        goto fail;
                    if (read_handle(q_file, &q_next, sizeof(struct q_chunk)) != sizeof(struct q_chunk))
                        goto fail;
                    q_dec_b = (((q_rect[2] << 8) + 0xFF) << 16) + q_header.w - q_rect[2] - 1;
                    q_dec_a = (((q_rect[2] << 8) + q_rect[3]) << 16)
                        + q_rect[1] * q_header.w + q_rect[0];
                } else {
                    if (read_handle(q_file, q_data + q_read_offset, q_chunk.size) != q_chunk.size)
                        goto fail;
                    if (read_handle(q_file, &q_next, sizeof(struct q_chunk)) != sizeof(struct q_chunk))
                        goto fail;
                }
                if (!q_subframe) {
                    q_frame_ready = 0;
                    q_frame_no++;
                }
                if (q_chunk.type == Q_FRAME9) {
                    q_frame_commit();
                    q_skip_frame = 1;
                    q_frame_ready = 1;
                    break;
                }
                q_read_offset = q_subframe ? q_chunk.size : 0;
                q_subframe = 0;
                if (q_next.type == Q_SUBFRAME) {
                    q_frame_commit();
                    q_frame_ready = 1;
                    q_subframe = 1;
                    if (read_handle(q_file, &q_next, sizeof(struct q_chunk)) != sizeof(struct q_chunk))
                        goto fail;
                    break;
                }
                if (q_skip_frame && q_read_offset) {
                    q_skip_frame = 0;
                    break;
                }
                if (q_next.type == Q_BLOCK) {
                    seek_handle(q_file, q_chunk.size, 1);
                    if (read_handle(q_file, &q_next, sizeof(struct q_chunk)) != sizeof(struct q_chunk))
                        goto fail;
                }
                if (q_next.type != Q_END)
                    return;
                /* fall through */
            case Q_END:
                seek_handle(q_file, q_header.loop, 0);
                if (read_handle(q_file, &q_next, sizeof(struct q_chunk)) != sizeof(struct q_chunk))
                    goto fail;
                q_frame_no = 0;
                return;
            case Q_SUBFRAME:
                q_subframe = 1;
                if (read_handle(q_file, &q_next, sizeof(struct q_chunk)) != sizeof(struct q_chunk))
                    goto fail;
                break;
            default:
                seek_handle(q_file, q_chunk.size, 1);
                if (read_handle(q_file, &q_next, sizeof(struct q_chunk)) != sizeof(struct q_chunk))
                    goto fail;
                q_frame_no++;
                break;
            }
        }
    }
fail:
    q_movie_close();
}

void q_frame_commit(void)
{
    if (q_file != 0 && !q_frame_ready) {
        q_frame_decode(q_data, q_cells[(unsigned short)q_dec_a]);
        dat_0dc928 = Q_DEC_0762C0;
        dat_0dc948 = Q_DEC_077180;
        dat_0dc968 = Q_DEC_077830;
        dat_0dc988 = Q_DEC_076590;
        dat_0dc9a8 = Q_DEC_076860;
        dat_0dc9c8 = Q_DEC_076F30;
        dat_0dc9e8 = Q_DEC_0773A0;
        mark_dirty_rows(q_top, q_bottom);
    }
}

void q_movie_blank_palette(void)
{
    int i;

    outp(0x3C8, 0);
    for (i = 0; i < 0xF8; i++) {
        outp(0x3C9, 0);
        outp(0x3C9, 0);
        outp(0x3C9, 0);
    }
}

void q_movie_restore_palette(void)
{
    unsigned char *p;
    int i;

    outp(0x3C8, 0);
    p = q_palette;
    for (i = 0; i < 0xF8; i++) {
        outp(0x3C9, *p++);
        outp(0x3C9, *p++);
        outp(0x3C9, *p++);
    }
}

int q_movie_sync_frame(int fps, int fade)
{
    int t, until;

    t = 0;
    if (q_file == 0)
        return 0;
    if (q_in_memory) {
        if (q_audio_sync && q_voice != 0) {
            if (q_palette_dirty) {
                q_palette_dirty = 0;
                if (fade) {
                    q_movie_blank_palette();
                    present_screen_cursor();
                    q_movie_restore_palette();
                } else {
                    q_movie_restore_palette();
                    present_screen_cursor();
                }
            } else
                present_screen_cursor();
        } else {
            until = 1000 / fps + q_frame_ticks - q_lag - 5;
            while (get_ticks() < until)
                ;
            t = get_ticks();
            if (q_palette_dirty) {
                q_palette_dirty = 0;
                if (fade) {
                    q_movie_blank_palette();
                    present_screen_cursor();
                    q_movie_restore_palette();
                } else {
                    q_movie_restore_palette();
                    present_screen_cursor();
                }
            } else
                present_screen_cursor();
            q_frame_ticks = get_ticks();
            q_lag = ((q_frame_ticks - t) * 15 + q_lag + 8) / 16;
            if (q_lag > 100)
                q_lag = 100;
        }
    } else {
        until = 1000 / fps + q_frame_ticks - q_lag - 5;
        while (get_ticks() < until)
            ;
        t = get_ticks();
        if (q_palette_dirty && fade) {
            q_palette_dirty = 0;
            q_movie_blank_palette();
            present_screen_cursor();
            q_movie_restore_palette();
        } else
            present_screen_cursor();
        q_frame_ticks = get_ticks();
        q_lag = (q_lag + (q_frame_ticks - t) * 15 + 8) / 16;
        if (q_lag > 100)
            q_lag = 100;
    }
    return t;
}

void q_movie_wait_ticks(int fps)
{
    int until;

    until = q_wait_ticks + 1000 / fps;
    while (get_ticks() < until)
        ;
    q_wait_ticks = get_ticks();
}

void q_movie_close(void)
{
    q_frames_shown = 0;
    q_frame_no = 0;
    if (q_prev_cells != 0) {
        free(q_prev_cells);
        q_prev_cells = 0;
    }
    q_background = 0;
    if (q_voice != 0) {
        sample_stop_release(q_voice);
        q_voice = 0;
    }
    if (q_file != 0) {
        close_handle(q_file);
        q_file = 0;
    }
}

void q_movie_shutdown(void)
{
    q_movie_close();
    if (q_data != 0) {
        free(q_data);
        q_data = 0;
    }
}
