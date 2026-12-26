/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "menu_node_pool.h"
#include "names/levels.h"

extern void crypto_free(void *memory);

/* Frees the data the pool owns, its node array and the pool itself. */
void script_vm_node_pool_free(MenuNodePool *pool)
{
    u32 i;

    for (i = 0; i < pool->capacity; ++i) {
        if (pool->nodes[i].data != NULL && (pool->nodes[i].ownership & 1)) {
            crypto_free(pool->nodes[i].data);
            pool->nodes[i].data = NULL;
        }
    }
    if ((pool->ownership & 2) && pool->nodes != NULL) {
        crypto_free(pool->nodes);
        pool->nodes = NULL;
    }
    pool->count = 0;
    if (pool->ownership & 1) {
        crypto_free(pool);
    }
}
