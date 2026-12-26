#include "common.h"
#include "names/levels.h"

// Initialise the pool: every entry in state 2, chained to the next one, free list from 0.

typedef struct MpMailEntry {
    s32 f0;
    char _p4[0xC - 0x4];
    u32 index;
    char _p10[0x20 - 0x10];
    u32 next_free;
} MpMailEntry;

typedef struct MpMailPool {
    char _p0[0x8];
    u32 capacity;
    u32 free_head;
    MpMailEntry entries[1];
} MpMailPool;

void mp_mail_pool_reset(MpMailPool *pool) {
    u32 i;

    for (i = 0; i < pool->capacity; i++) {
        pool->entries[i].index = i;
        pool->entries[i].f0 = 2;
        pool->entries[i].next_free = i + 1;
    }
    pool->free_head = 0;
}
