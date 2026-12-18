/* Saving and loading the game, SC3.EXE 0x17F60-0x182EF: into a file or a memory block, as a
   sequence of chunks (header, GOLB, DIAG, QUEU, SYST, PLAN, RACE, OBJS, DIGS, COLO, FLEE)
   ending with a magic number. */
extern char dat_0a5d80[];           /* "w+b" */
extern char dat_0a5d84[];           /* "GOLB" */
extern char dat_0a5d8c[];           /* "DIAG" */
extern char dat_0a5d94[];           /* "QUEU" */
extern char dat_0a5d9c[];           /* "SYST" */
extern char dat_0a5da4[];           /* "PLAN" */
extern char dat_0a5dac[];           /* "RACE" */
extern char dat_0a5db4[];           /* "OBJS" */
extern char dat_0a5dbc[];           /* "DIGS" */
extern char dat_0a5dc4[];           /* "COLO" */
extern char dat_0a5dcc[];           /* "FLEE" */
extern char dat_0a5dd4[];           /* "END!" */
extern char dat_0a5ddc[];           /* "rb" */
extern char dat_0a5de0[];           /* "WARNING: BAD SAVE DATA\n" */
extern void **save_mem_block;
extern unsigned save_mem_pos;
extern int save_file;

void *mem_alloc(unsigned size);
void mem_free(void *handle);
int open_handle(char *name, char *mode);
int read_handle(int fh, void *buf, int n);
int write_handle(int n, char *buf, int count);
void close_handle(int fh);
int printf(char *fmt, ...);
int key_get(void);
void restore_loaded_view(void);
void *memset(void *p, int c, unsigned n);
void *memcpy(void *d, void *s, unsigned n);
#pragma intrinsic(memcpy)

void save_chunk_header(void);
void load_chunk_header(void);
void save_chunk_golb(void);
void load_chunk_golb(void);
void save_chunk_diag(void);
void load_chunk_diag(void);
void save_chunk_queu(void);
void load_chunk_queu(void);
void save_chunk_syst(void);
void load_chunk_syst(void);
void save_chunk_plan(void);
void load_chunk_plan(void);
void save_chunk_race(void);
void load_chunk_race(void);
void save_chunk_objs(void);
void load_chunk_objs(void);
void save_chunk_digs(void);
void load_chunk_digs(void);
void save_chunk_colo(void);
void load_chunk_colo(void);
void save_chunk_flee(void);
void load_chunk_flee(void);

void sub_017f90(void);
char save_game(char *name);
void save_register_chunk(char *tag, void (*f)(void));
void load_register_chunk(char *tag, void (*f)(void));
void save_write_raw(void *p, unsigned n);
void load_read_raw(void *p, unsigned n);

char sub_017f60(void)
{
    sub_017f90();
    save_game(0);
    save_mem_block = mem_alloc(save_mem_pos);
    if (!save_mem_block)
        return 0;
    save_game(0);
    return 1;
}

void sub_017f90(void)
{
    if (save_mem_block) {
        mem_free(save_mem_block);
        save_mem_block = 0;
    }
    save_mem_pos = 0;
}

char save_game(char *name)
{
    unsigned magic;

    if (name) {
        save_file = open_handle(name, dat_0a5d80);
        if (!save_file)
            return 0;
    }
    save_register_chunk(0, save_chunk_header);
    save_register_chunk(dat_0a5d84, save_chunk_golb);
    save_register_chunk(dat_0a5d8c, save_chunk_diag);
    save_register_chunk(dat_0a5d94, save_chunk_queu);
    save_register_chunk(dat_0a5d9c, save_chunk_syst);
    save_register_chunk(dat_0a5da4, save_chunk_plan);
    save_register_chunk(dat_0a5dac, save_chunk_race);
    save_register_chunk(dat_0a5db4, save_chunk_objs);
    save_register_chunk(dat_0a5dbc, save_chunk_digs);
    save_register_chunk(dat_0a5dc4, save_chunk_colo);
    save_register_chunk(dat_0a5dcc, save_chunk_flee);
    save_register_chunk(dat_0a5dd4, 0);
    magic = 0x42861537;
    save_write_raw(&magic, 4);
    if (name) {
        close_handle(save_file);
        save_file = 0;
    }
    return 1;
}

char load_game(char *name)
{
    unsigned magic;

    if (name) {
        save_file = open_handle(name, dat_0a5ddc);
        if (!save_file)
            return 0;
    }
    load_register_chunk(0, load_chunk_header);
    load_register_chunk(dat_0a5d84, load_chunk_golb);
    load_register_chunk(dat_0a5d8c, load_chunk_diag);
    load_register_chunk(dat_0a5d94, load_chunk_queu);
    load_register_chunk(dat_0a5d9c, load_chunk_syst);
    load_register_chunk(dat_0a5da4, load_chunk_plan);
    load_register_chunk(dat_0a5dac, load_chunk_race);
    load_register_chunk(dat_0a5db4, load_chunk_objs);
    load_register_chunk(dat_0a5dbc, load_chunk_digs);
    load_register_chunk(dat_0a5dc4, load_chunk_colo);
    load_register_chunk(dat_0a5dcc, load_chunk_flee);
    load_register_chunk(dat_0a5dd4, 0);
    load_read_raw(&magic, 4);
    if (magic != 0x42861537) {
        printf(dat_0a5de0);
        key_get();
    }
    restore_loaded_view();
    if (name) {
        close_handle(save_file);
        save_file = 0;
    }
    return 1;
}

void save_register_chunk(char *tag, void (*f)(void))
{
    if (f)
        f();
}

void load_register_chunk(char *tag, void (*f)(void))
{
    if (f)
        f();
}

void save_write_raw(void *p, unsigned n)
{
    if (save_file) {
        write_handle(save_file, p, n);
        return;
    }
    if (save_mem_block)
        memcpy((char *)*save_mem_block + save_mem_pos, p, n);
    save_mem_pos += n;
}

void load_read_raw(void *p, unsigned n)
{
    memset(p, 0, n);
    if (save_file) {
        read_handle(save_file, p, n);
        return;
    }
    if (save_mem_block)
        memcpy(p, (char *)*save_mem_block + save_mem_pos, n);
    save_mem_pos += n;
}
