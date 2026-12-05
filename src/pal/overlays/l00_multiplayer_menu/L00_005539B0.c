/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "menu_node_pool.h"

extern s32 func_L00_00554050(MenuNodePool *, u32);
extern void *func_0011A518(void *, s32, u32);

void func_L00_005539B0(MenuNodePool *pool)
{
    u32 i;

    for (i = 0; i < pool->capacity; ++i) {
        if (pool->nodes[i].data != NULL && (pool->nodes[i].ownership & 1)) {
            func_L00_004FB228(pool->nodes[i].data);
            pool->nodes[i].data = NULL;
        }
    }
    if ((pool->ownership & 2) && pool->nodes != NULL) {
        func_L00_004FB228(pool->nodes);
        pool->nodes = NULL;
    }
    pool->count = 0;
    if (pool->ownership & 1) {
        func_L00_004FB228(pool);
    }
}

s32 func_L00_00553A90(const MenuNode *node, s32 expected)
{
    s32 type = node->type;
    u32 flags;
    if (type == expected) {
        goto checkFlags;
    }
reject:
    return 7;
checkFlags:
    flags = node->flags;
    if (flags & 0xC0) {
        goto reject;
    }
    return ((u32)(type - 16) < 2) == ((flags >> 5) & 1) ? 0 : 7;
}

s32 func_L00_00554460(MenuNodePool *pool, u32 *index)
{
    u32 count = pool->count;
    s32 result;

    if (count >= pool->capacity) {
        result = func_L00_00554050(pool, (count + 2) * 2);
        if (result != 0) {
            return result;
        }
        count = pool->count;
    }
    *index = count;
    func_0011A518(&pool->nodes[pool->count++], 0, sizeof(MenuNode));
    return 0;
}
