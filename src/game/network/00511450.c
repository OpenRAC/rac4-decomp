#include "common.h"

typedef struct Type2 {
    s32 f0;
    s32 f4;
    void (*f8)(void *);
    void (*fC)(void *);
} Type2;

typedef struct Type1 {
    u32 f0;
    struct Type1 *f4;
    struct Type1 *f8;
    Type2 *fC;
} Type1;

extern s32 D_00220B88;
extern s32 D_00220B90;
extern Type1 *D_339254[];

/* Pops a node from the indexed free list, links it into the active list, and initializes it. */
Type1 *func_00511450(u32 *arg0, s32 arg1) {
    u32 idx = (*arg0 & D_00220B90) >> D_00220B88;
    Type1 **freeSlot = &D_339254[idx];
    Type1 **activeSlot = &(D_339254 - 7)[idx];
    Type1 *node = *freeSlot;

    if (node != 0) {
        Type1 *next = node->f4;
        *freeSlot = next;
        next->f8 = 0;
        node->f8 = 0;
        node->f4 = *activeSlot;
        if (*activeSlot != 0) {
            (*activeSlot)->f8 = node;
        }
        *activeSlot = node;
        node->f0 = *arg0;
        node->fC->fC(node);
        if (arg1 != 0) {
            node->fC->f8(node);
        }
        return node;
    }
    return 0;
}
