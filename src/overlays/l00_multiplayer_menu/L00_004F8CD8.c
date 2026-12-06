/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

/* C adapted from rac3-decomp func_L39_004BCED8 */

typedef struct Type1 {
    s32 f00;
    struct Type1 *f04;
    unsigned long f08;
} Type1;

typedef struct Type2 {
    Type1 **f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    u32 f10;
    u32 f14;
    u32 f18;
    u8 pad1C[0x38 - 0x1C];
    unsigned long f38;
    unsigned long f40;
    unsigned long f48;
    unsigned long f50;
    u8 pad58[0xA0 - 0x58];
    s32 fA0;
} Type2;

extern void *func_004FAD00(void *, s32, s32);
extern unsigned long func_00130480(unsigned long, unsigned long);

void func_L00_004F8CD8(Type2 *t) {
    u32 old;
    Type1 **newb;
    Type1 **pp;
    Type1 *n;
    Type1 **nb;
    u32 newsize;
    u32 i;
    unsigned long size;

    old = t->f14;
    newb = &t->f00[old + t->f18];
    t->f0C++;
    t->f38++;
    t->f14 = old + 1;
    pp = &t->f00[old];
    *newb = 0;
    size = t->f10;
    while ((n = *pp) != 0) {
        if (func_00130480(n->f08, size) != old) {
            *pp = n->f04;
            n->f04 = *newb;
            *newb = n;
        } else {
            pp = &n->f04;
        }
    }
    if (t->f14 >= t->f18) {
        newsize = t->f10 * 2;
        nb = func_004FAD00(t->f00, t->f10 * 8, t->f10 * 4);
        if (nb == 0) {
            t->f14 = 0;
            t->fA0++;
            return;
        }
        for (i = t->f10; i < newsize; i++) {
            nb[i] = 0;
        }
        t->f00 = nb;
        t->f18 = t->f10;
        t->f10 = newsize;
        t->f40++;
        t->f14 = 0;
    }
}
