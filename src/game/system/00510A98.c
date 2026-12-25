#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
};

extern s32 D_003D37A0_[];
#define D_003D37A0 (D_003D37A0_[0])

/* Constructs an empty block pool: sets its vtable and clears the other fields. Returns the pool. */
void *func_00510A98(Type1 *pool) {
    pool->f4 = 0;
    pool->f0 = &D_003D37A0;
    pool->f8 = 0;
    pool->fC = 0;
    pool->f18 = 0;
    pool->f10 = 0;
    pool->f14 = 0;
    return pool;
}
