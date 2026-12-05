/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004BD050). */
extern void *func_L00_004FAD00(void *, s32, s32);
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
    u8 pad1C[0x48 - 0x1C];
    unsigned long removed;
    unsigned long shrinks;
    u8 pad58[0xA0 - 0x58];
    s32 fails;
} Type3;

void func_L00_004F8E50(Type3 *t) {
    Type2 *last;
    Type2 *n;
    Type2 **nb;

    last = t->buckets[t->p + t->maxp - 1];
    t->buckets[t->p + t->maxp - 1] = 0;
    if (t->p == 0) {
        nb = func_L00_004FAD00(t->buckets, (t->size >> 1) * 4, t->size * 4);
        if (nb == 0) {
            t->fails++;
            return;
        }
        t->shrinks++;
        t->size >>= 1;
        t->maxp >>= 1;
        t->p = t->maxp - 1;
        t->buckets = nb;
    } else {
        t->p--;
    }
    t->count--;
    t->removed++;
    n = t->buckets[t->p];
    if (n == 0) {
        t->buckets[t->p] = last;
    } else {
        while (n->next != 0) {
            n = n->next;
        }
        n->next = last;
    }
}
