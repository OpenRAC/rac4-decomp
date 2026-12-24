/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "menu_node_pool.h"

extern void func_L00_004FAD28(void *memory);

/* Frees the data the pool owns, its node array and the pool itself. */
void func_L00_005534B0(MenuNodePool *pool)
{
    u32 i;

    for (i = 0; i < pool->capacity; ++i) {
        if (pool->nodes[i].data != NULL && (pool->nodes[i].ownership & 1)) {
            func_L00_004FAD28(pool->nodes[i].data);
            pool->nodes[i].data = NULL;
        }
    }
    if ((pool->ownership & 2) && pool->nodes != NULL) {
        func_L00_004FAD28(pool->nodes);
        pool->nodes = NULL;
    }
    pool->count = 0;
    if (pool->ownership & 1) {
        func_L00_004FAD28(pool);
    }
}
