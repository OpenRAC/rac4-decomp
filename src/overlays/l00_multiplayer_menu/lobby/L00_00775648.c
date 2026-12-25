#include "common.h"

// Take an entry from the pool's free list (+0xC, next index at +0x20), or return 0.

typedef struct PoolEntry {
    s32 f0;
    char _p4[0x20 - 0x4];
    u32 next_free;
} PoolEntry;

typedef struct EntryPool {
    char _p0[0x8];
    u32 capacity;
    u32 free_head;
    PoolEntry entries[1];
} EntryPool;

PoolEntry *func_L00_00775648(EntryPool *pool) {
    PoolEntry *entry = 0;
    u32 i = pool->free_head;

    if (i < pool->capacity) {
        entry = &pool->entries[i];
        pool->free_head = entry->next_free;
        entry->next_free = pool->capacity;
    }
    return entry;
}
