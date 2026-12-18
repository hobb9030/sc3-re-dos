/* Reading and writing through DOS handles, the text database, SC3.EXE 0x13050-0x1355F:
   gw_fread, gw_fwrite, load_text_db, text_db_close, sub_013430. */
#pragma pack(1)
struct text_entry {                     /* 6 bytes */
    unsigned short size;
    char pad[4];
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
extern unsigned short dat_0ae7e2, dat_0ae7ee, dat_0ae7e0;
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

unsigned gw_fread(void *buf, unsigned size, unsigned n, int h)
{
    unsigned r;

    r = read_handle(h, buf, n * size) / size;
    if (r <= 0)
        printf(dat_0a014c);
    return r;
}

unsigned gw_fwrite(void *buf, unsigned size, unsigned n, int h)
{
    unsigned r;

    r = write_handle(h, buf, size * n) / size;
    if (r < n)
        printf(dat_0a0168);
    return r;
}

int load_text_db(void)
{
    unsigned short i;
    unsigned short offs[0x100];

    dat_0e054c = open_handle((char *)save_chunk_table, dat_0a0184);
    if (dat_0e054c == 0) {
        printf(dat_0a0188, (char *)save_chunk_table);
        exit_game(1);
    }
    gw_fread(&dat_0ae7e4, 2, 1, dat_0e054c);
    gw_fread(dat_0dfe40, 6, dat_0ae7e4, dat_0e054c);
    for (i = 0; i < dat_0ae7e4; i++) {
        if (dat_0dfe40[i].size > dat_0ae7e8)
            dat_0ae7e8 = dat_0dfe40[i].size;
        dat_0ae7ea += dat_0dfe40[i].size;
    }
    dat_0e0554 = malloc(dat_0ae7e8 * 2);
    if (dat_0e0554 == 0) {
        printf(dat_0ae7f0);
        exit_game(1);
    }
    ptr_set_owner(dat_0e0554, 0x13);
    dat_0e0544 = tell_handle(dat_0e054c);
    seek_handle(dat_0e054c, dat_0ae7ea * 2, 1);
    gw_fread(&dat_0e0560, 2, 1, dat_0e054c);
    dat_0e0548 = malloc(dat_0e0560 * 2);
    if (dat_0e0548 == 0) {
        printf(dat_0ae7f0);
        exit_game(1);
    }
    ptr_set_owner(dat_0e0548, 0x13);
    gw_fread(dat_0e0548, 2, dat_0e0560, dat_0e054c);
    gw_fread(&dat_0e055e, 2, 1, dat_0e054c);
    if (dat_0e055e > 0) {
        gw_fread(offs, 2, dat_0e055e, dat_0e054c);
        gw_fread(&dat_0e055c, 2, 1, dat_0e054c);
        dat_0e0550 = malloc(dat_0e055c);
        if (dat_0e0550 == 0) {
            printf(dat_0ae7f0);
            exit_game(1);
        }
        ptr_set_owner(dat_0e0550, 0x13);
        gw_fread(dat_0e0550, 1, dat_0e055c, dat_0e054c);
        for (i = 0; i < dat_0e055e; i++)
            dat_0dfa40[i] = dat_0e0550 + offs[i];
    }
    dat_0e0540 = tell_handle(dat_0e054c);
    for (dat_0e0564 = 0xC00; dat_0e0564 >= 0x400; dat_0e0564 -= 0x100)
        if (dat_0e0558 = malloc(dat_0e0564))
            break;
    if (dat_0e0558 == 0) {
        printf(dat_0ae7f0);
        exit_game(1);
    }
    ptr_set_owner(dat_0e0558, 0x13);
    dat_0e0562 = 0;
    return 0;
}

void text_db_close(void)
{
    if (dat_0e054c)
        close_handle(dat_0e054c);
    dat_0ae7e4 = 0;
    free(dat_0e0558);
    free(dat_0e0554);
    free(dat_0e0548);
    free(dat_0e0550);
}

/* drop the oldest text from the cache */
void sub_013430(void)
{
    unsigned short i, best, n, rest, off;
    short idx;
    struct text_cache *p;

    if (dat_0ae7e2 == 0)
        return;
    idx = -1;
    best = 0;
    for (i = 0; i < dat_0ae7e2; i++) {
        if (best < dat_0e0440[i].age) {
            best = dat_0e0440[i].age;
            idx = i;
        }
    }
    if (idx < 0)
        return;
    p = &dat_0e0440[idx];
    off = p->off;
    for (n = 0; dat_0e0558[off + n]; n++)
        ;
    n++;
    rest = dat_0e0562 - off - n;
    if (rest)
        memmove(dat_0e0558 + off, &dat_0e0558[off + n], rest);
    dat_0e0562 -= n;
    rest = dat_0ae7e2 - idx - 1;
    if (rest)
        memmove(p, p + 1, rest * 8);
    dat_0ae7e2--;
    dat_0ae7ee++;
    for (i = idx; i < dat_0ae7e2; i++)
        dat_0e0440[i].off -= n;
}
