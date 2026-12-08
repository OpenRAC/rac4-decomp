/* cflags: -fno-opt-stack */
/* Not matched: PAL SCES_532.85.
 * Exact, but only with func_0011F338 and func_0011F398 taking the reent pointer.
 * Retail passes reent_ptr to the malloc lock/unlock calls, but src/core/0011F338.c and
 * src/core/0011F398.c define them as (void), so it stays out of src/ until those agree.
 * Reproduce: python3 tools/check_func.py --version pal func_00125B30 nonmatching/pal/core/func_00125B30.c --diff
 */
/* Algorithm reference: Doug Lea malloc 2.6.4, newlib 8a0efa53e44919bcf5ccb1d3353618a82afdf8bc.
 * A version of malloc/free/realloc written by Doug Lea and released to the public domain.
 * Matching reconstruction, not an unchanged vendor file. */
#include "common.h"

typedef struct mc {
    u32 prev_size;
    u32 size;
    struct mc *fd;
    struct mc *bk;
} *mchunkptr;

extern void *func_00124F98(s32, u32);
extern void func_001256C8(s32, void *);
extern void func_0011F338(s32);
extern void func_0011F398(s32);
extern void func_0011A370(void *, void *, s32);
extern mchunkptr D_00164220[];

#define av_ D_00164220
#define bin_at(i) ((mchunkptr)((char *)&av_[2 * (i) + 2] - 8))
#define top (bin_at(0)->fd)
#define chunk2mem(p) ((void *)((char *)(p) + 8))
#define mem2chunk(mem) ((mchunkptr)((char *)(mem) - 8))
#define chunksize(p) ((p)->size & ~3)
#define chunk_at_offset(p, s) ((mchunkptr)((char *)(p) + (s)))
#define next_chunk(p) ((mchunkptr)((char *)(p) + ((p)->size & ~1)))
#define prev_chunk(p) ((mchunkptr)((char *)(p) - ((p)->prev_size)))
#define inuse(p) ((((mchunkptr)(((char *)(p)) + ((p)->size & ~1)))->size) & 1)
#define prev_inuse(p) ((p)->size & 1)
#define set_head_size(p, s) ((p)->size = (((p)->size & 1) | (s)))
#define set_head(p, s) ((p)->size = (s))
#define set_inuse_bit_at_offset(p, s) (((mchunkptr)((char *)(p) + (s)))->size |= 1)
#define unlink(P, BK, FD) \
    { \
        BK = P->bk; \
        FD = P->fd; \
        FD->bk = BK; \
        BK->fd = FD; \
    }

/* Copies a chunk: unrolled for up to nine words, memcpy beyond. */
#define MALLOC_COPY(dest, src, nbytes) \
    do { \
        u32 mcsz = (nbytes); \
        if (mcsz <= 9 * sizeof(mcsz)) { \
            u32 *mcsrc = (u32 *)(src); \
            u32 *mcdst = (u32 *)(dest); \
            if (mcsz >= 5 * sizeof(mcsz)) { \
                *mcdst++ = *mcsrc++; \
                *mcdst++ = *mcsrc++; \
                if (mcsz >= 7 * sizeof(mcsz)) { \
                    *mcdst++ = *mcsrc++; \
                    *mcdst++ = *mcsrc++; \
                    if (mcsz >= 9 * sizeof(mcsz)) { \
                        *mcdst++ = *mcsrc++; \
                        *mcdst++ = *mcsrc++; \
                    } \
                } \
            } \
            *mcdst++ = *mcsrc++; \
            *mcdst++ = *mcsrc++; \
            *mcdst = *mcsrc; \
        } else { \
            func_0011A370(dest, src, mcsz); \
        } \
    } while (0)

void *func_00125B30(s32 reent_ptr, void *oldmem, u32 bytes) {
    u32 nb;
    mchunkptr oldp;
    u32 oldsize;
    mchunkptr newp;
    u32 newsize;
    void *newmem;
    mchunkptr next;
    u32 nextsize;
    mchunkptr prev;
    u32 prevsize;
    mchunkptr remainder;
    u32 remainder_size;
    mchunkptr bck;
    mchunkptr fwd;

    if (oldmem == 0) {
        return func_00124F98(reent_ptr, bytes);
    }

    func_0011F338(reent_ptr);

    newp = oldp = mem2chunk(oldmem);
    newsize = oldsize = chunksize(oldp);

    nb = (bytes + 19 < 31) ? 16 : ((bytes + 19) & ~15);

    if (oldsize < nb) {
        next = chunk_at_offset(oldp, oldsize);
        if (next == top || !inuse(next)) {
            nextsize = chunksize(next);
            if (next == top) {
                if (nextsize + newsize >= nb + 16) {
                    newsize += nextsize;
                    top = chunk_at_offset(oldp, nb);
                    set_head(top, (newsize - nb) | 1);
                    set_head_size(oldp, nb);
                    func_0011F398(reent_ptr);
                    return chunk2mem(oldp);
                }
            } else if (nextsize + newsize >= nb) {
                unlink(next, bck, fwd);
                newsize += nextsize;
                goto split;
            }
        } else {
            next = 0;
            nextsize = 0;
        }

        if (!prev_inuse(oldp)) {
            prev = prev_chunk(oldp);
            prevsize = chunksize(prev);

            if (next != 0) {
                if (next == top) {
                    if (nextsize + prevsize + newsize >= nb + 16) {
                        unlink(prev, bck, fwd);
                        newp = prev;
                        newsize += prevsize + nextsize;
                        newmem = chunk2mem(newp);
                        MALLOC_COPY(newmem, oldmem, oldsize - 4);
                        top = chunk_at_offset(newp, nb);
                        set_head(top, (newsize - nb) | 1);
                        set_head_size(newp, nb);
                        func_0011F398(reent_ptr);
                        return newmem;
                    }
                } else if (nextsize + prevsize + newsize >= nb) {
                    unlink(next, bck, fwd);
                    unlink(prev, bck, fwd);
                    newp = prev;
                    newsize += nextsize + prevsize;
                    newmem = chunk2mem(newp);
                    MALLOC_COPY(newmem, oldmem, oldsize - 4);
                    goto split;
                }
            }

            if (prev != 0 && prevsize + newsize >= nb) {
                unlink(prev, bck, fwd);
                newp = prev;
                newsize += prevsize;
                newmem = chunk2mem(newp);
                MALLOC_COPY(newmem, oldmem, oldsize - 4);
                goto split;
            }
        }

        newmem = func_00124F98(reent_ptr, bytes);

        if (newmem == 0) {
            func_0011F398(reent_ptr);
            return 0;
        }

        if ((newp = mem2chunk(newmem)) == next_chunk(oldp)) {
            newsize += chunksize(newp);
            newp = oldp;
            goto split;
        }

        MALLOC_COPY(newmem, oldmem, oldsize - 4);
        func_001256C8(reent_ptr, oldmem);
        func_0011F398(reent_ptr);
        return newmem;
    }

split:
    remainder_size = newsize - nb;

    if (remainder_size >= 16) {
        remainder = chunk_at_offset(newp, nb);
        set_head_size(newp, nb);
        set_head(remainder, remainder_size | 1);
        set_inuse_bit_at_offset(remainder, remainder_size);
        func_001256C8(reent_ptr, chunk2mem(remainder));
    } else {
        set_head_size(newp, newsize);
        set_inuse_bit_at_offset(newp, newsize);
    }

    func_0011F398(reent_ptr);
    return chunk2mem(newp);
}
