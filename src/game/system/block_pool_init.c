#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct BlockPool BlockPool;
struct BlockPool {
    s32 vtable;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
};

extern s32 block_pool_vtable_view[];
#define D_003D37A0 (D_003D37A0_[0])

/* Constructs an empty block pool: sets its vtable and clears the other fields. Returns the pool. */
void *block_pool_init(BlockPool *pool) {
    pool->f4 = 0;
    pool->vtable = &block_pool_vtable;
    pool->f8 = 0;
    pool->fC = 0;
    pool->f18 = 0;
    pool->f10 = 0;
    pool->f14 = 0;
    return pool;
}
