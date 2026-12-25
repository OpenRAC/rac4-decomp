/* cflags: -mno-split-addresses */
#include "menu_node_pool.h"
#include "names/levels.h"

/* Initializes a node table with the given array, count and capacity, and marks it as owning its
   memory when no array is given. */
void ber_node_table_init(MenuNodePool *pool, s32 nodes, s32 count, s32 capacity) {
    pool->count = count;
    pool->capacity = capacity;
    if (nodes == 0) {
        pool->ownership = 2;
    } else {
        pool->ownership = 0;
    }
    pool->nodes = (MenuNode *)nodes;
}
