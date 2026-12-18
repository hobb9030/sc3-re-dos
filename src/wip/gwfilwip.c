/* Reading and writing through DOS handles, the text database, drafts: text_decompress
   (0x13560), text_get (0x136C0).
   Rewrite round, 24.11: text_decompress 53 -> 51 (--exact): the goto version rewritten as two
   while loops (same code - the loops are found from the flow graph) plus a declaration order
   (search.py). Left: the original keeps h in ebp and len on the stack (load/inc/store), ours
   the reverse; c is re-read with movsx after its store and dat_0ae7e0 is tested in memory.
   Tried: `short dat_0ae7e0`, `volatile int len` (h gets ebp, but `inc dword ptr`),
   `c = ~node`, `c = -(node + 1)` (46 lines but inc/neg instead of neg/dec - not kept),
   `node = -node - 1; c = node`, c assigned in both branches.
   text_get 142 -> 100: a local `num = key` (the original keeps (unsigned short)key in a stack
   slot [esp+4] used by the third loop and the text_decompress argument) and the cache hit reads
   `off` before clearing `age`. Left: register choices, loop 2 of the cache hit hoists the count
   (the original re-reads dat_0ae7e2 every iteration), the `return 0` epilogue copy, the order of
   base/off in the returns. Tried: `return off + base`, `&base[off]`, `unsigned short
   *dat_0e0554`. */

#pragma pack(1)
struct text_entry {                     /* 6 bytes */
    unsigned short size;                /* texts in the file */
    long bytes;                         /* their compressed size */
};
struct text_cache {                     /* 8 bytes: a text decompressed in the cache */
    int id;
    unsigned short off;                 /* in dat_0e0558 */
    unsigned short age;
};
#pragma pack()

extern int dat_0e054c;                  /* the file */
extern unsigned short dat_0ae7e4;       /* the number of texts */
extern struct text_entry dat_0dfe40[];
extern unsigned short dat_0ae7e8;       /* the largest text */
extern unsigned short dat_0ae7ea;       /* the sum of the sizes */
extern void *dat_0e0554, *dat_0e0548;
extern char *dat_0e0558;               /* the cache of decompressed texts */
extern char *dat_0e0550;                /* the words of the dictionary */
extern char *dat_0dfa40[];
extern long dat_0e0544, dat_0e0540;
extern unsigned short dat_0e0560, dat_0e055e, dat_0e055c, dat_0e0564, dat_0e0562;
extern struct text_cache dat_0e0440[];
extern unsigned short dat_0ae7e2, dat_0ae7ee, dat_0ae7e0, dat_0ae7e6, dat_0ae7ec;
extern char dat_0a019c[];
extern char dat_0ae808;                 /* a slow machine: voice off in messages */
extern unsigned char q_header[];
extern int q_frame_no;
extern unsigned char palette_lut[768];
extern char dat_0a01c4[];
extern char dat_0a014c[], dat_0a0168[], dat_0a0184[], dat_0a0188[], dat_0ae7f0[];

void save_chunk_table(void);            /* data in the code object: the file name first */
int printf(char *fmt, ...);
void exit_game(int code);
int open_handle(char *name, char *mode);
long tell_handle(int n);
int seek_handle(int n, long pos, int how);
void close_handle(int n);
int read_handle(int n, char *buf, int count);
int write_handle(int n, char *buf, int count);
void *malloc(int size);
void *memmove(void *dst, void *src, unsigned n);
char *strcpy(char *d, char *s);
#pragma intrinsic(strcpy)
int free(void *p);
void ptr_set_owner(void *p, int owner);
int ini_get_fallback(char *key, int index, char *out, int outmax);
char voice_enabled(void);
char voice_enable(char on);
char *build_asset_path(int kind, int n);
int q_movie_open(char *name, unsigned bufsize);
void q_movie_close(void);
int get_ticks(void);
void q_movie_render_frame(void);
void q_frame_commit(void);
int q_movie_sync_frame(int fps, int fade);
int clear_screen(short color);
void play_sfx(short n, int loops, void *eos);
void sfx_prepare(short n);
void sfx_stop(short n);
void hide_mouse_cursor(void);
void present_screen_cursor(void);
void reset_palette_lut(void);
void fade_out_palette(unsigned char *pal, short step);
void delay_ticks(int n);
int poll_event(void);
int poll_input_event(void);
void music_set_sequence_volume(short n, unsigned char v, int ms);
void set_cursor_arrow(void);
unsigned gw_fread(void *buf, unsigned size, unsigned n, int h);

/* Huffman decoding of NBYTES bytes of the file into OUT: TREE[TREELEN] holds pairs of children,
   a negative child is a leaf -(code + 1); code 0x1A announces that the next code is a word of
   WORDS. Returns the length. */
int text_decompress(char *out, unsigned short nbytes, int h, short *tree, int treelen, char **words, unsigned short nwords)
{
    int len;
    short c;
    int root;
    short node;
    unsigned char byte;
    char bits;
    char *p;

    len = 0;
    c = -1;
    root = treelen - 2;
    dat_0ae7e0 = 0;
    bits = 0;
    while (nbytes > 0 || c != 0) {
        node = root;
        while (nbytes > 0 || c != 0) {
            if (!bits) {
                if (!nbytes) {
                    c = nbytes;
                    break;
                }
                gw_fread(&byte, 1, 1, h);
                nbytes--;
                bits = 8;
            }
            node = tree[node | (byte & 1)];
            bits--;
            byte >>= 1;
            if (node < 0) {
                c = -node - 1;
                if (dat_0ae7e0) {
                    if (c < nwords && *words[c]) {
                        p = words[c];
                        do {
                            *out++ = *p++;
                            len++;
                        } while (*p);
                    }
                    dat_0ae7e0 = 0;
                } else if (c == 0x1A && nwords) {
                    dat_0ae7e0 = 1;
                } else {
                    *out++ = c;
                    len++;
                }
                break;
            }
        }
    }
    return len;
}

void sub_013430(void);
int text_decompress(char *out, unsigned short nbytes, int h, short *tree, int treelen, char **words, unsigned short nwords);

/* the text of a text id 0xF0ffffnn (file ff, number nn), decompressed into the cache; any other
   value is a pointer and is returned as it is */
char *text_get(char *id)
{
    unsigned key;
    unsigned short i, j, file, num, off;
    long pos;
    char *buf;
    int len;

    if (((unsigned)id & 0xFF000000) != 0xF0000000)
        return id;
    key = (unsigned)id & 0xFFFFFF;
    for (i = 0; i < dat_0ae7e2; i++) {
        if (key == dat_0e0440[i].id) {
            for (j = 0; j < i; j++)
                dat_0e0440[j].age++;
            for (j++; j < dat_0ae7e2; j++)
                dat_0e0440[j].age++;
            off = dat_0e0440[i].off;
            dat_0e0440[i].age = 0;
            return dat_0e0558 + off;
        }
    }
    file = key >> 16;
    num = key;
    if (file >= dat_0ae7e4 || num >= dat_0dfe40[file].size)
        return 0;
    if (file != dat_0ae7e6) {
        pos = dat_0e0544;
        for (j = 0; j < file; j++)
            pos += dat_0dfe40[j].size * 2;
        seek_handle(dat_0e054c, pos, 0);
        gw_fread(dat_0e0554, 2, dat_0dfe40[file].size, dat_0e054c);
        dat_0ae7e6 = file;
    }
    pos = dat_0e0540;
    for (j = 0; j < file; j++)
        pos += dat_0dfe40[j].bytes;
    for (j = 0; j < num; j++)
        pos += ((unsigned short *)dat_0e0554)[j];
    seek_handle(dat_0e054c, pos, 0);
    buf = malloc(dat_0e0564);
    if (buf == 0) {
        dat_0ae7ee += dat_0ae7e2;
        dat_0ae7e2 = 0;
        buf = dat_0e0558;
    }
    len = text_decompress(buf, ((unsigned short *)dat_0e0554)[num], dat_0e054c, dat_0e0548, (short)dat_0e0560, dat_0dfa40, dat_0e055e);
    buf[(unsigned short)len] = 0;
    if (buf == dat_0e0558) {
        dat_0e0440[dat_0ae7e2].id = key;
        dat_0e0562 = len;
        dat_0e0440[dat_0ae7e2].off = 0;
        off = 0;
        dat_0e0440[dat_0ae7e2].age = 0;
    } else {
        while (dat_0e0562 + (unsigned short)len >= dat_0e0564) {
            if (dat_0ae7e2 == 0) {
                printf(dat_0a019c, dat_0e0562, (unsigned short)len, dat_0e0564);
                return 0;
            }
            sub_013430();
        }
        if ((unsigned)(dat_0ae7e2 + 1) >= 0x20)
            sub_013430();
        for (j = 0; j < dat_0ae7e2; j++)
            dat_0e0440[j].age++;
        off = dat_0e0562;
        dat_0e0440[dat_0ae7e2].id = key;
        dat_0e0440[dat_0ae7e2].off = off;
        dat_0e0440[dat_0ae7e2].age = 0;
        strcpy(dat_0e0558 + off, buf);
        dat_0e0562 += len;
        free(buf);
    }
    dat_0ae7e2++;
    dat_0ae7ec++;
    return dat_0e0558 + off;
}
