/* Memory manager, SC3.EXE 0x6B930-0x6BC60 (see mem.h): handles (movable blocks),
   malloc, realloc, free. */
#include "mem.h"

int mem_free_slot(void)
{
    int i, r;

    r = -1;
    if (mem_handles)
        for (i = 0; i < max_handles; i++)
            if (mem_handles[i] == 0) {
                r = i;
                break;
            }
    return r;
}

unsigned *mem_alloc(int size)
{
    int h;
    struct mblock *b;
    unsigned *r;

    r = 0;
    if ((h = mem_free_slot()) >= 0) {
        mem_compact();
        if ((b = mem_find_space(size, 1)) != 0) {
            b->flags = 0x80;
            b->handle = h;
            r = &mem_handles[h];
            *r = b->addr;
        }
    }
    return r;
}

unsigned mem_size(unsigned *h)
{
    struct mblock *b;

    b = mem_find_block(*h);
    if (b && (b->flags & 0x80))
        return b->size;
    return 0;
}

unsigned *mem_shrink(unsigned *h, int size)
{
    struct mblock *b;

    if (h) {
        b = mem_find_block(*h);
        if (b && (b->flags & 0x80) && *h == mem_handles[b->handle] && size <= b->size) {
            b->size = (size + 0xF) & 0xFFFFF0;
            mem_compact();
        }
    }
    return h;
}

int mem_free(unsigned *h)
{
    struct mblock *b;
    int r;
    unsigned *p;

    r = -1;
    if (h) {
        b = mem_find_block(*h);
        if (b && (b->flags & 0x80) && *h == *(p = &mem_handles[b->handle])) {
            *p = 0;
            mem_remove_block(b);
            r = 0;
        }
    }
    return r;
}

int mem_lock(unsigned *h)
{
    struct mblock *b;
    int r;

    r = -1;
    if (h) {
        b = mem_find_block(*h);
        if (b && (b->flags & 0x80) && *h == mem_handles[b->handle]) {
            b->flags |= 0x10;
            r = 0;
        }
    }
    return r;
}

int mem_unlock(unsigned *h)
{
    struct mblock *b;
    int r;

    r = -1;
    if (h) {
        b = mem_find_block(*h);
        if (b && (b->flags & 0x80) && *h == mem_handles[b->handle]) {
            b->flags &= ~0x10;
            r = 0;
        }
    }
    return r;
}

void *low_alloc(int size)
{
    struct mblock *b;

    mem_compact();
    b = mem_find_space(size, 2);
    return b ? (void *)b->addr : 0;
}

void *malloc(size_t size)
{
    struct mblock *b;

    mem_compact();
    b = mem_find_space(size, 0);
    return b ? (void *)b->addr : 0;
}

unsigned ptr_size(void *p)
{
    struct mblock *b;

    b = mem_find_block((unsigned)p);
    if (b && !(b->flags & 0x80))
        return b->size;
    return 0;
}

void *realloc(void *p, size_t size)
{
    int owner;
    void *q;

    owner = mem_owner(p);
    free(p);
    mem_no_compact = 1;
    q = malloc(size);
    mem_no_compact = 0;
    if (q) {
        if (q != p)
            memmove(q, p, size);
        ptr_set_owner(q, owner);
    }
    return q;
}

int free(void *p)
{
    struct mblock *b;
    int r;

    r = -1;
    if (p) {
        b = mem_find_block((unsigned)p);
        if (b && !(b->flags & 0x80)) {
            mem_remove_block(b);
            r = 0;
        }
    }
    return r;
}
