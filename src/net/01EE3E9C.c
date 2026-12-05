/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Blk {
    u32 f0;
    u32 f4;
    s32 f8;
    u32 fC;
    struct Blk *f10;
    u8 data[1];
} Blk;

extern void func_0011A370(u8 *, u8 *, s32);
extern s32 func_0011AB04(u8 *);
Blk *func_01EE3CEC(Blk *, u32);
extern void *func_01EE3DB0(Blk *pool, u32 n);

/* Appends run s2 to the pool record whose data starts at s1 (or copies s1+s2 into new storage); returns the data. */
u8 *func_01EE3E9C(Blk *pool, u8 *s1, u32 n1, u8 *s2, u32 n2)
{
    Blk *b;
    u8 *d;
    u32 n;
    u32 pad;
    u32 size;

    if (n1 == 0) {
        n1 = func_0011AB04(s1);
    }
    if (n2 == 0) {
        n2 = func_0011AB04(s2);
    }
    for (b = pool; b != 0; b = b->f10) {
        if (&b->data[b->fC] == s1) {
            break;
        }
    }
    if (b == 0) {
        n = n1 + n2;
        d = func_01EE3DB0(pool, n + 1);
        func_0011A370(d, s1, n1);
        func_0011A370(d + n1, s2, n2);
        d[n] = 0;
        return d;
    }
    if (n2 < b->f0 - b->f4) {
        d = &b->data[b->fC];
        func_0011A370(d + n1, s2, n2);
        b->f4 += n2;
        b->data[b->f4] = 0;
    } else {
        pad = 8 - ((n1 + n2 + 1) & 7);
        size = n1 + pad;
        b = func_01EE3CEC(pool, size + n2 + 1);
        if (b == 0) {
            return 0;
        }
        b->fC = b->f4;
        d = &b->data[b->f4];
        func_0011A370(d, s1, n1);
        b->f4 += n1;
        func_0011A370(&b->data[b->f4], s2, n2);
        b->f4 += n2;
        b->data[b->f4] = 0;
        b->f4++;
    }
    b->f4 = b->f4 - (b->f4 & 7) + 8;
    return d;
}
