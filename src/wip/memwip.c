/* Drafts of the memory manager (SC3.EXE 0x6ACF0-0x6BD6C, see mem.h), not matching yet:
   the logic is the original's, the registers and stack slots are not.
   mem_purge (0x6B4D0): matches (rewrite round 24.11): a chain of `continue`s, the owner
   index in an int local `o`, and the block size first in a local (`sz = b->size; if (sz <
   need / level)`) - that load is what puts level/need in the original's stack slots.
   mem_find_space (0x6B5D0): 74 -> 51 lines (--exact) by `size += 0xF; size &= 0xFFFFF0;` (from
   permute.py); left: r in ebp (original edi) and i of the downward loops in esi (ecx); the
   descending loops hoist the mem_blocks load. Tried (rewrite round, 24.11): all 120 declaration
   orders (no change), end/next per loop or inline, a `gap` local, goto retry / return in the
   loop, `next - end >= size`, while(--i >= 0) - none moves r; one `return` (goto out) is
   44 lines but puts the 0 in ebp: the original has two returns.
   mem_compact (0x6B7C0): 38 -> 15 lines: first loop takes `n = &mem_blocks[i + 1]` and keeps
   end and dst in one variable (`dst = b->size + src; ... dst = next + src - dst;`), the second
   loop has its own `s2` for the next block's address. Left: the second loop does not spill
   handle*4 through [esp] as the original, and the registers of the last store of the first
   loop (ebx/edx). Tried: 720 declaration orders (no change), swapping b/n roles in the second
   loop (worse), store forms/order, operand order of the handle compare.
   mem_largest_free (0x6BC60): 14 -> 7 lines with `end`, `next`, `gap` locals (wave 4, 24.11);
   left: best in ecx and end in ebx (original the other way). Tried: all declaration orders,
   int/unsigned for each of best/end/next/gap, a block pointer, `best < gap`, `(gap = ..) >`,
   while loop, no gap local, permute.py 8 rounds (only a semantics-changing `short best`).
   mem_total_free (0x6BCB0): sum gets ecx, not ebx; the end/next/gap form is worse (17) here.
   copy_skip (0x6BD40): matches (wave 4) with `int key` and `*s != (unsigned char)key` (the int
   parameter is what goes through the stack into ch) and a local copy p of d; equiv.py ok.
   Near round (24.11): mem_largest_free - no end local (gap only / full expression), gap reused
   in next or end, `for (best = 0, i = 0;..)`, while, `continue`, ?: - all 7 or worse. mem_compact
   - loop 2 with next/src instead of s2, b/n roles swapped in loop 1, `mem_handles[n->handle] ==
   s2` (same 15): the [esp] spill of handle*4 in loop 2 does not come back. */
#include "../mem.h"

struct mblock *mem_find_space(int size, unsigned kind)
{
    struct mblock *r;
    int i, purged;
    unsigned end, next;

    if (size < 1)
        return 0;
    size += 0xF;
    size &= 0xFFFFF0;
    r = 0;
    purged = 0;
    for (;;) {
        switch (kind) {
        case 2:
            for (i = 0; i < mem_nblocks; i++) {
                end = mem_blocks[i].addr + mem_blocks[i].size;
                next = mem_blocks[i + 1].addr;
                if (next >= 0x100000)
                    break;
                if (size <= next - end) {
                    r = mem_insert_block(end, size);
                    break;
                }
            }
            break;
        case 0:
            for (i = mem_nblocks - 1; i >= 0; i--) {
                end = mem_blocks[i].addr + mem_blocks[i].size;
                next = mem_blocks[i + 1].addr;
                if (size <= next - end) {
                    r = mem_insert_block(next - size, size);
                    break;
                }
            }
            break;
        case 1:
            for (i = 0; i < mem_nblocks; i++) {
                end = mem_blocks[i].addr + mem_blocks[i].size;
                next = mem_blocks[i + 1].addr;
                if (end > 0x100000 && size <= next - end) {
                    r = mem_insert_block(end, size);
                    break;
                }
            }
            if (r == 0) {
                for (i = mem_nblocks - 1; i >= 0; i--) {
                    end = mem_blocks[i].addr + mem_blocks[i].size;
                    next = mem_blocks[i + 1].addr;
                    if (size <= next - end) {
                        r = mem_insert_block(next - size, size);
                        break;
                    }
                }
            }
            break;
        }
        if (r || purged)
            break;
        mem_purge_until(size, 0x40);
        purged = 1;
    }
    return r;
}

void mem_compact(void)
{
    int i;
    struct mblock *b;
    struct mblock *n;
    unsigned src;
    unsigned s2;
    unsigned dst;
    unsigned next;

    if (mem_no_compact)
        return;
    for (i = mem_nblocks - 1; i >= 0; i--) {
        b = &mem_blocks[i];
        n = &mem_blocks[i + 1];
        src = b->addr;
        dst = b->size + src;
        next = n->addr;
        if (dst < 0x100000 && dst < next && (b->flags & 0x80) && !(b->flags & 0x10)
                && src == mem_handles[b->handle]) {
            dst = next + src - dst;
            memmove((void *)dst, (void *)src, b->size);
            b->addr = dst;
            mem_handles[b->handle] = dst;
        }
    }
    for (i = 0; i < mem_nblocks; i++) {
        b = &mem_blocks[i];
        n = &mem_blocks[i + 1];
        dst = b->addr + b->size;
        s2 = n->addr;
        if (dst > 0x100000 && dst < s2 && (n->flags & 0x80) && !(n->flags & 0x10)
                && s2 == mem_handles[n->handle]) {
            memmove((void *)dst, (void *)s2, n->size);
            n->addr = dst;
            mem_handles[n->handle] = dst;
        }
    }
}

unsigned mem_largest_free(void)
{
    int i;
    unsigned best, end, next, gap;

    best = 0;
    for (i = 0; i < mem_nblocks - 1; i++) {
        end = mem_blocks[i].addr + mem_blocks[i].size;
        next = mem_blocks[i + 1].addr;
        gap = next - end;
        if (gap > best)
            best = gap;
    }
    return best;
}

unsigned mem_total_free(unsigned min)
{
    int i;
    unsigned sum, gap;

    sum = 0;
    for (i = 0; i < mem_nblocks - 1; i++) {
        gap = mem_blocks[i + 1].addr - (mem_blocks[i].addr + mem_blocks[i].size);
        if (gap >= min)
            sum += gap;
    }
    return sum;
}
