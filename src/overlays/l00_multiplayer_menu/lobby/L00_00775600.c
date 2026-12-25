#include "common.h"

// Initialise the pool: every entry in state 2, chained to the next one, free list from 0.

typedef struct PoolEntry {
    s32 f0;
    char _p4[0xC - 0x4];
    u32 fC;
    char _p10[0x20 - 0x10];
    u32 next_free;
} PoolEntry;

typedef struct EntryPool {
    char _p0[0x8];
    u32 capacity;
    u32 free_head;
    PoolEntry entries[1];
} EntryPool;

void func_L00_00775600(EntryPool *pool) {
    u32 i;

    for (i = 0; i < pool->capacity; i++) {
        pool->entries[i].fC = i;
        pool->entries[i].f0 = 2;
        pool->entries[i].next_free = i + 1;
    }
    pool->free_head = 0;
}
