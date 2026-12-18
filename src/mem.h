/* Memory manager, SC3.EXE 0x6ACF0-0x6BD6C: mem.c, memfind.c, mempurg.c, memhnd.c,
   memxor.c and the drafts in wip/memwip.c. At start-up one big block of
   protected memory (_nmalloc) and one of conventional memory (DOS through DPMI)
   are taken; a sorted table of 16-byte block records describes them. Blocks are
   plain (malloc, free, realloc) or movable ones reached through a handle (a slot
   of mem_handles holding the address: mem_alloc, mem_free); unlocked movable
   blocks are moved together by mem_compact. Each block has an owner; an owner
   may register a purge function that frees its blocks when memory runs short.
   Limits come from the environment (LECPROTALLOC, LECREALALLOC, ...). */
#ifndef MEM_H
#define MEM_H

#include <stdio.h>
#include <string.h>

#pragma pack(1)
struct mblock {                 /* 0x10 bytes */
    unsigned addr;              /* +0x00 */
    short handle;               /* +0x04: slot in mem_handles, -1 = none */
    int size;                   /* +0x06 */
    unsigned char flags;        /* +0x0A: 0x80 movable, 0x20 purgeable, 0x10 locked */
    unsigned char owner;        /* +0x0B */
    unsigned pad;
};
#pragma pack()

extern unsigned prot_max_alloc, prot_min_leave, real_max_alloc, real_min_leave;
extern unsigned failed_adjust, master_table_size, max_handles;
extern int mem_no_compact;
extern unsigned prot_size;
extern void *prot_base;
extern unsigned real_size;
extern unsigned real_base;
extern unsigned short real_selector;
extern struct mblock *mem_blocks;
extern int mem_nblocks;
extern unsigned *mem_handles;
extern int mem_owner_count;
extern char *mem_owner_names[32];
extern int (*mem_purge_fn[32])(void *p);
extern FILE dat_0dd690;
extern char dat_0ac588[], dat_0ac598[], dat_0ac5a0[], dat_0ac5b8[], dat_0ac5d0[], dat_0ac5e0[],
            dat_0ac5f8[], dat_0ac610[], dat_0ac61c[], dat_0ac620[], dat_0ac634[], dat_0ac644[],
            dat_0ac65c[], dat_0ac66c[], dat_0ac680[], dat_0ac6f8[], dat_0ac768[], dat_0ac814[],
            dat_0ac930[], dat_0ac9d4[];

/* stdlib.h is not included: free here returns a status. */
int atexit(void (*fn)(void));
char *getenv(const char *name);
void *malloc(size_t size);
void *realloc(void *p, size_t size);
int free(void *p);
void *_nmalloc(unsigned size);
void _nfree(void *p);
unsigned dos_alloc(unsigned size, unsigned short *sel);
int dos_free(unsigned short sel);
unsigned dos_avail(void);
unsigned dpmi_avail(void);
int key_get(void);
void exit_game(int code);

struct mblock *mem_insert_block(unsigned addr, unsigned size);
void mem_remove_block(struct mblock *b);
struct mblock *mem_find_space(int size, unsigned kind);
struct mblock *mem_find_block(unsigned addr);
void mem_compact(void);
int mem_set_purge(int n, int (*fn)(void *p));
unsigned mem_largest_free(void);
void ptr_set_owner(void *p, int owner);
int mem_owner(void *p);
void mem_purge(int level, int need);
void mem_purge_until(unsigned need, int max_level);
int mem_free_slot(void);
unsigned mem_total_free(unsigned min);

#endif
