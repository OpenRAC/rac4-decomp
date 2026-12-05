/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004BCED8). */
extern void *func_L00_004FAD00(void *, s32, s32);
extern unsigned long func_00130480(unsigned long, unsigned long);

typedef struct Type2 {
    s32 pad0;
    struct Type2 *next;
    unsigned long key;
} Type2;

typedef struct Type3 {
    Type2 **buckets;
    s32 pad4;
    s32 pad8;
    s32 count;
    u32 size;
    u32 p;
    u32 maxp;
    u8 pad1C[0x38 - 0x1C];
    unsigned long added;
    unsigned long grows;
    unsigned long removed;
    unsigned long shrinks;
    u8 pad58[0xA0 - 0x58];
    s32 fails;
} Type3;

void func_L00_004F8CD8(Type3 *t) {
    u32 old;
    Type2 **newb;
    Type2 **pp;
    Type2 *n;
    Type2 **nb;
    u32 newsize;
    u32 i;
    unsigned long size;

    old = t->p;
    newb = &t->buckets[old + t->maxp];
    t->count++;
    t->added++;
    t->p = old + 1;
    pp = &t->buckets[old];
    *newb = 0;
    size = t->size;
    while ((n = *pp) != 0) {
        if (func_00130480(n->key, size) != old) {
            *pp = n->next;
            n->next = *newb;
            *newb = n;
        } else {
            pp = &n->next;
        }
    }
    if (t->p >= t->maxp) {
        newsize = t->size * 2;
        nb = func_L00_004FAD00(t->buckets, t->size * 8, t->size * 4);
        if (nb == 0) {
            t->p = 0;
            t->fails++;
            return;
        }
        for (i = t->size; i < newsize; i++) {
            nb[i] = 0;
        }
        t->buckets = nb;
        t->maxp = t->size;
        t->size = newsize;
        t->grows++;
        t->p = 0;
    }
}
