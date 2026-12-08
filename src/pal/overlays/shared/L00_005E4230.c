#include "common.h"

typedef struct {
    u8 pad0[0x2];
    s16 f2;
    u8 f4;
    u8 f5;
    u8 pad6[0x2];
} Type1;

extern s32 D_002225D8;
extern s32 D_002225DC;
extern Type1 D_00270EC0[];

static inline void merge(Type1 *first, Type1 *last, s32 idx, s32 size) {
    s32 next;

    if (first->f5 != idx) {
        first->f2 = size;
        next = first->f5;
        first->f5 = last->f5;
        last->f5 = D_002225DC;
        D_002225DC = next;
    }
}

/* Walks the block list from D_002225D8, merges each run of free blocks into its first one and frees the rest to D_002225DC */
void func_L00_005E4230(void) {
    Type1 *cur;
    Type1 *prev;
    Type1 *first;
    s32 found;
    s32 idx;
    s32 size;

    cur = NULL;
    idx = D_002225D8;
    found = 0;
    while (idx != 0xFF) {
        prev = cur;
        cur = &D_00270EC0[idx];
        if (found) {
            if (cur->f4 != 0) {
                merge(first, prev, idx, size);
                found = 0;
            } else {
                size += cur->f2;
            }
        } else if (cur->f4 == 0) {
            size = cur->f2;
            first = cur;
            found = 1;
        }
        idx = cur->f5;
    }
    if (found) {
        merge(first, cur, idx, size);
    }
}
