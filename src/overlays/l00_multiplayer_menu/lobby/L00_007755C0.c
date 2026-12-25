#include "common.h"

// Set up the pool header (state 2, size, size capacity) and call func_L00_00775600.

typedef struct EntryPool {
    s32 f0;
    s32 f4;
    s32 capacity;
    s32 fC;
} EntryPool;

extern void func_L00_00775600(EntryPool *arg0);

EntryPool *func_L00_007755C0(EntryPool *pool, s32 size, s32 capacity) {
    pool->f0 = 2;
    pool->capacity = capacity;
    pool->fC = capacity;
    pool->f4 = size;
    func_L00_00775600(pool);
    return pool;
}
