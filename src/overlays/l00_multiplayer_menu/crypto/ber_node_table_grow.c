/* cflags: @ee29 -O2 -G0 */
#include "menu_node_pool.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memset(void *, s32, s32);
extern void *func_004FAD00(void *, s32, s32);
extern void *crypto_malloc(unsigned int);

/* Grows a node table to the requested capacity and rebases the links between nodes if the array
   moved. Returns 0, 5 if out of memory or 6 if the table does not own its memory. */
s32 ber_node_table_grow(MenuNodePool *pool, u32 new_capacity) {
    MenuNode *old_nodes;
    MenuNode *end;
    MenuNode *new_nodes;
    u32 i;
    u32 q;
    s32 moved;

    if (pool->count >= new_capacity) {
        return 0;
    }
    if (pool->ownership & 2) {
    if (pool->nodes == 0) {
        moved = 0;
        new_nodes = crypto_malloc(new_capacity * sizeof(MenuNode));
        libc_memset(new_nodes, 0, new_capacity * sizeof(MenuNode));
    } else {
        moved = 1;
        new_nodes = func_004FAD00(pool->nodes, new_capacity * sizeof(MenuNode), pool->capacity * sizeof(MenuNode));
        libc_memset(&new_nodes[pool->capacity], 0, (new_capacity - pool->capacity) * sizeof(MenuNode));
    }
    if (new_nodes == 0) {
        return 5;
    }
    old_nodes = pool->nodes;
    if (old_nodes != new_nodes && moved) {
        end = &old_nodes[pool->count];
        for (i = 0; i < pool->count; i++) {
            q = new_nodes[i].parent;
            if (q >= (u32)old_nodes && q <= (u32)end) {
                q = (u32)&new_nodes[(MenuNode *)q - old_nodes];
                new_nodes[i].parent = q;
            }
            q = new_nodes[i].next_sibling;
            if (q >= (u32)old_nodes && q <= (u32)end) {
                q = (u32)&new_nodes[(MenuNode *)q - old_nodes];
                new_nodes[i].next_sibling = q;
            }
            q = new_nodes[i].first_child;
            if (q >= (u32)old_nodes && q <= (u32)end) {
                q = (u32)&new_nodes[(MenuNode *)q - old_nodes];
                new_nodes[i].first_child = q;
            }
        }
    }
    pool->capacity = new_capacity;
    pool->nodes = new_nodes;
    return 0;
    }
    return 6;
}
