/* Memory manager, SC3.EXE 0x6ACF0-0x6B4D0 (see mem.h): start-up and shutdown,
   owners and purge functions, the block table. */
#include "mem.h"

void mem_shutdown(void)
{
    _nfree(prot_base);
    dos_free(real_selector);
}

void mem_read_env(void)
{
    char *s;
    unsigned b, a, v;
    int n;

    if ((s = getenv(dat_0ac588)) != 0 && (n = sscanf(s, dat_0ac598, &a, &b)) > 0) {
        if (a < 0x400)
            a = 0x400;
        else if (a > 0x8000)
            a = 0x8000;
        printf(dat_0ac5a0, prot_max_alloc = a << 10);
        if (n > 1) {
            if (b > 0x800)
                b = 0x800;
            printf(dat_0ac5b8, prot_min_leave = b << 10);
        }
    }
    if ((s = getenv(dat_0ac5d0)) != 0 && (n = sscanf(s, dat_0ac598, &a, &b)) > 0) {
        if (a > 0x280)
            a = 0x280;
        printf(dat_0ac5e0, real_max_alloc = a << 10);
        if (n > 1) {
            if (b > 0x200)
                b = 0x200;
            printf(dat_0ac5f8, real_min_leave = b << 10);
        }
    }
    if ((s = getenv(dat_0ac610)) != 0 && sscanf(s, dat_0ac61c, &v) > 0) {
        if (v > 0x10000)
            v = 0x10000;
        else if (v < 0x10)
            v = 0x10;
        printf(dat_0ac620, failed_adjust = v);
    }
    if ((s = getenv(dat_0ac634)) != 0 && sscanf(s, dat_0ac61c, &v) > 0) {
        if (v > 0x1000)
            v = 0x1000;
        else if (v < 0x800)
            v = 0x800;
        printf(dat_0ac644, master_table_size = v);
    }
    if ((s = getenv(dat_0ac65c)) != 0 && sscanf(s, dat_0ac61c, &v) > 0) {
        if (v > 0xC00)
            v = 0xC00;
        else if (v < 0x600)
            v = 0x600;
        printf(dat_0ac66c, max_handles = v);
    }
}

void mem_init(void)
{
    unsigned min, pad, base;

    if (prot_base)
        return;
    mem_read_env();
    prot_size = dpmi_avail();
    if (prot_size > prot_min_leave)
        prot_size -= prot_min_leave;
    if (prot_size > prot_max_alloc)
        prot_size = prot_max_alloc;
    min = prot_size >> 1;
    for (;;) {
        prot_base = _nmalloc(prot_size);
        if (prot_base || min > prot_size)
            break;
        prot_size -= failed_adjust;
    }
    if (prot_base == 0) {
        printf(dat_0ac680);
        exit_game(0x10);
    }
    pad = (unsigned)prot_base & 0xF;
    if (pad)
        pad = 0x10 - pad;
    base = (unsigned)prot_base + pad;
    prot_size = (prot_size - pad) & 0x7FFFFFF0;
    mem_blocks = (struct mblock *)base;
    memset(mem_blocks, 0, master_table_size << 4);
    mem_blocks[0].addr = 0;
    mem_blocks[0].handle = -1;
    mem_blocks[0].size = 0;
    mem_blocks[0].flags = 0x10;
    mem_blocks[0].owner = 1;
    mem_blocks[1].addr = prot_size + base;
    mem_blocks[1].handle = -1;
    mem_blocks[1].size = 0;
    mem_blocks[1].flags = 0x10;
    mem_blocks[1].owner = 1;
    mem_nblocks = 1;
    mem_insert_block(base, master_table_size << 4)->owner = 2;
    real_size = dos_avail();
    if (real_size > real_min_leave)
        real_size -= real_min_leave;
    if (real_size > real_max_alloc)
        real_size = real_max_alloc;
    min = real_size >> 1;
    for (;;) {
        real_base = dos_alloc(real_size, &real_selector);
        if (real_selector || min > real_size)
            break;
        real_size -= failed_adjust;
    }
    if (real_selector == 0) {
        printf(dat_0ac6f8);
        exit_game(0x10);
    }
    mem_blocks[0].size = real_base;
    mem_insert_block(real_base + real_size, base - (real_base + real_size))->owner = 1;
    mem_handles = malloc(max_handles * 4);
    ptr_set_owner(mem_handles, 2);
    memset(mem_handles, 0, max_handles * 4);
    memset(mem_purge_fn, 0, sizeof(mem_purge_fn));
    mem_owner_count = 0x16;
    if (prot_size < 0xFFC00) {
        fprintf(stderr, dat_0ac768, 0xFFC00 - prot_size);
        if (key_get() != 0x1B)
            exit_game(0x10);
    } else if (prot_size < 0x1FFC00) {
        fprintf(stderr, dat_0ac814, 0x1FFC00 - prot_size);
        if (key_get() == 0x1B)
            exit_game(0x10);
    }
    if (real_size < 0x3FC00) {
        fprintf(stderr, dat_0ac930, 0x3FC00 - real_size);
        if (key_get() != 0x1B)
            exit_game(0x10);
    } else if (real_size < 0x3FC00) {
        fprintf(stderr, dat_0ac9d4, 0x3FC00 - real_size);
        if (key_get() == 0x1B)
            exit_game(0x10);
    }
    atexit(mem_shutdown);
}

int mem_add_owner(int (*fn)(void *p), char *name)
{
    int n;

    if (mem_owner_count >= 32)
        return 0;
    n = mem_owner_count;
    mem_owner_names[mem_owner_count++] = name;
    mem_set_purge(n, fn);
    return n;
}

int mem_set_purge(int n, int (*fn)(void *p))
{
    if (n >= 3 && n < mem_owner_count)
        mem_purge_fn[n] = fn;
    return n;
}

void mem_set_owner(unsigned *h, int owner)
{
    struct mblock *b;

    b = mem_find_block(*h);
    if (b && (b->flags & 0x80)) {
        if (owner == 0)
            b->flags &= ~0x20;
        else if (mem_purge_fn[owner])
            b->flags |= 0x20;
        b->owner = owner;
    }
}

int mem_owner(void *p)
{
    struct mblock *b;

    b = mem_find_block((unsigned)p);
    return b ? b->owner : 0;
}

void ptr_set_owner(void *p, int owner)
{
    struct mblock *b;

    b = mem_find_block((unsigned)p);
    if (b && !(b->flags & 0x80)) {
        b->flags &= ~0x10;
        if (owner == 0)
            b->flags &= ~0x20;
        else if (mem_purge_fn[owner])
            b->flags |= 0x20;
        b->owner = owner;
    }
}

struct mblock *mem_insert_block(unsigned addr, unsigned size)
{
    int i;

    for (i = 1; i < mem_nblocks && addr > mem_blocks[i].addr; i++)
        ;
    memmove(&mem_blocks[i + 1], &mem_blocks[i], (mem_nblocks - i) * 0x10 + 0x10);
    mem_nblocks++;
    memset(&mem_blocks[i], 0, sizeof(struct mblock));
    mem_blocks[i].addr = addr;
    mem_blocks[i].handle = -1;
    mem_blocks[i].size = size;
    mem_blocks[i].flags = 0x10;
    mem_blocks[i].owner = 0;
    return &mem_blocks[i];
}

void mem_remove_block(struct mblock *b)
{
    memmove(b, b + 1, mem_nblocks * 0x10 - ((char *)b - (char *)mem_blocks));
    memset(&mem_blocks[mem_nblocks], 0, sizeof(struct mblock));
    mem_nblocks--;
}
