/* cflags: -fno-opt-stack */
/* Not matched: PAL SCES_532.85.
 * Exact, but only with one-argument prototypes for func_0011F338 and func_0011F398.
 * Retail passes reent_ptr to the malloc lock/unlock calls, but src/core/0011F338.c and
 * src/core/0011F398.c define them with no argument, so it stays out of src/.
 * Reproduce: python3 tools/check_func.py --version pal func_00124F98 nonmatching/pal/core/func_00124F98.c --diff
 */
/* Algorithm reference: Doug Lea malloc 2.6.4, newlib 8a0efa53e44919bcf5ccb1d3353618a82afdf8bc (_malloc_r).
 * A version of malloc/free/realloc written by Doug Lea and released to the public domain.
 * Matching reconstruction, not an unchanged vendor file. */
#include "common.h"

typedef struct mc {
    u32 prev_size;
    u32 size;
    struct mc *fd;
    struct mc *bk;
} *mchunkptr;

extern void func_0011F338(s32);
extern void func_0011F398(s32);
extern void func_00124D30(s32, u32);
extern mchunkptr D_00164220[];

#define av_ D_00164220
#define bin_at(i) ((mchunkptr)((char *)&av_[2 * (i) + 2] - 8))
#define next_bin(b) ((mchunkptr)((char *)(b) + 8))
#define prev_bin(b) ((mchunkptr)((char *)(b) - 8))
#define first(b) ((b)->fd)
#define last(b) ((b)->bk)
#define top (bin_at(0)->fd)
#define last_remainder (bin_at(1))
#define binblocks (bin_at(0)->size)
#define chunksize(p) ((p)->size & ~3)
#define chunk2mem(p) ((void *)((char *)(p) + 8))
#define chunk_at_offset(p, s) ((mchunkptr)((char *)(p) + (s)))
#define set_inuse_bit_at_offset(p, s) (((mchunkptr)((char *)(p) + (s)))->size |= 1)
#define set_head(p, s) ((p)->size = (s))
#define set_foot(p, s) (((mchunkptr)((char *)(p) + (s)))->prev_size = (s))
#define long_sub_size_t(x, y) (((x) < (y)) ? -((long)((y) - (x))) : ((long)((x) - (y))))
#define unlink(P, BK, FD) \
    { \
        BK = P->bk; \
        FD = P->fd; \
        FD->bk = BK; \
        BK->fd = FD; \
    }
#define link_last_remainder(P) \
    { \
        last_remainder->fd = last_remainder->bk = P; \
        P->fd = P->bk = last_remainder; \
    }
#define clear_last_remainder (last_remainder->fd = last_remainder->bk = last_remainder)
#define smallbin_index(sz) (((u32)(sz)) >> 3)
#define bin_index(sz) \
    (((((u32)(sz)) >> 9) == 0) ? (((u32)(sz)) >> 3) : \
     ((((u32)(sz)) >> 9) <= 4) ? 56 + (((u32)(sz)) >> 6) : \
     ((((u32)(sz)) >> 9) <= 20) ? 91 + (((u32)(sz)) >> 9) : \
     ((((u32)(sz)) >> 9) <= 84) ? 110 + (((u32)(sz)) >> 12) : \
     ((((u32)(sz)) >> 9) <= 340) ? 119 + (((u32)(sz)) >> 15) : \
     ((((u32)(sz)) >> 9) <= 1364) ? 124 + (((u32)(sz)) >> 18) : 126)
#define idx2binblock(ii) ((long)1 << ((ii) / 4))
#define mark_binblock(ii) (binblocks |= idx2binblock(ii))
#define frontlink(P, S, IDX, BK, FD) \
    { \
        if (S < 512) { \
            IDX = smallbin_index(S); \
            mark_binblock(IDX); \
            BK = bin_at(IDX); \
            FD = BK->fd; \
            P->bk = BK; \
            P->fd = FD; \
            FD->bk = BK->fd = P; \
        } else { \
            IDX = bin_index(S); \
            BK = bin_at(IDX); \
            FD = BK->fd; \
            if (FD == BK) { \
                mark_binblock(IDX); \
            } else { \
                while (FD != BK && S < chunksize(FD)) { \
                    FD = FD->fd; \
                } \
                BK = FD->bk; \
            } \
            P->bk = BK; \
            P->fd = FD; \
            FD->bk = BK->fd = P; \
        } \
    }

void *func_00124F98(s32 reent_ptr, u32 bytes) {
    mchunkptr victim;
    u32 victim_size;
    s32 idx;
    mchunkptr bin;
    mchunkptr remainder;
    long remainder_size;
    s32 remainder_index;
    unsigned long block;
    s32 startidx;
    mchunkptr fwd;
    mchunkptr bck;
    mchunkptr q;
    u32 nb = (bytes + 4 + 15 < 16 + 15) ? 16 : (bytes + 4 + 15) & ~15;

    func_0011F338(reent_ptr);

    if (nb < 504) {
        idx = smallbin_index(nb);
        q = bin_at(idx);
        victim = last(q);
        if (victim != q) {
            victim_size = chunksize(victim);
            unlink(victim, bck, fwd);
            set_inuse_bit_at_offset(victim, victim_size);
            func_0011F398(reent_ptr);
            return chunk2mem(victim);
        }
        idx += 2;
    } else {
        idx = bin_index(nb);
        bin = bin_at(idx);
        for (victim = last(bin); victim != bin; victim = victim->bk) {
            victim_size = chunksize(victim);
            remainder_size = long_sub_size_t(victim_size, nb);
            if (remainder_size >= 16) {
                --idx;
                break;
            } else if (remainder_size >= 0) {
                unlink(victim, bck, fwd);
                set_inuse_bit_at_offset(victim, victim_size);
                func_0011F398(reent_ptr);
                return chunk2mem(victim);
            }
        }
        ++idx;
    }

    if ((victim = last_remainder->fd) != last_remainder) {
        victim_size = chunksize(victim);
        remainder_size = long_sub_size_t(victim_size, nb);
        if (remainder_size >= 16) {
            remainder = chunk_at_offset(victim, nb);
            set_head(victim, nb | 1);
            link_last_remainder(remainder);
            set_head(remainder, remainder_size | 1);
            set_foot(remainder, remainder_size);
            func_0011F398(reent_ptr);
            return chunk2mem(victim);
        }
        clear_last_remainder;
        if (remainder_size >= 0) {
            set_inuse_bit_at_offset(victim, victim_size);
            func_0011F398(reent_ptr);
            return chunk2mem(victim);
        }
        frontlink(victim, victim_size, remainder_index, bck, fwd);
    }

    if ((block = idx2binblock(idx)) <= binblocks) {
        if ((block & binblocks) == 0) {
            idx = (idx & ~3) + 4;
            block <<= 1;
            while ((block & binblocks) == 0) {
                idx += 4;
                block <<= 1;
            }
        }
        for (;;) {
            startidx = idx;
            q = bin = bin_at(idx);
            do {
                for (victim = last(bin); victim != bin; victim = victim->bk) {
                    victim_size = chunksize(victim);
                    remainder_size = long_sub_size_t(victim_size, nb);
                    if (remainder_size >= 16) {
                        remainder = chunk_at_offset(victim, nb);
                        set_head(victim, nb | 1);
                        unlink(victim, bck, fwd);
                        link_last_remainder(remainder);
                        set_head(remainder, remainder_size | 1);
                        set_foot(remainder, remainder_size);
                        func_0011F398(reent_ptr);
                        return chunk2mem(victim);
                    } else if (remainder_size >= 0) {
                        set_inuse_bit_at_offset(victim, victim_size);
                        unlink(victim, bck, fwd);
                        func_0011F398(reent_ptr);
                        return chunk2mem(victim);
                    }
                }
                bin = next_bin(bin);
                if (idx < 63) {
                    bin = next_bin(bin);
                    ++idx;
                }
            } while ((++idx & 3) != 0);

            do {
                if ((startidx & 3) == 0) {
                    binblocks &= ~block;
                    break;
                }
                --startidx;
                q = prev_bin(q);
            } while (first(q) == q);

            if ((block <<= 1) <= binblocks && (block != 0)) {
                while ((block & binblocks) == 0) {
                    idx += 4;
                    block <<= 1;
                }
            } else {
                break;
            }
        }
    }

    remainder_size = long_sub_size_t(chunksize(top), nb);
    if (chunksize(top) < nb || remainder_size < 16) {
        func_00124D30(reent_ptr, nb);
        remainder_size = long_sub_size_t(chunksize(top), nb);
        if (chunksize(top) < nb || remainder_size < 16) {
            func_0011F398(reent_ptr);
            return 0;
        }
    }
    victim = top;
    set_head(victim, nb | 1);
    top = chunk_at_offset(victim, nb);
    set_head(top, remainder_size | 1);
    func_0011F398(reent_ptr);
    return chunk2mem(victim);
}
