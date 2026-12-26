/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "menu_node_pool.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern s32 ber_node_table_grow(MenuNodePool *, u32);
extern void *libc_memset(void *, s32, u32);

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

/* Checks that a node is a universal node of the expected tag with the right constructed bit for
   that tag. Returns 0 or 7. */
s32 ber_node_check_type(const MenuNode *node, s32 expected)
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

/* Takes the next free node from the node table, growing it if needed, clears it and stores its
   index. Returns 0 or an error. */
s32 ber_node_alloc(MenuNodePool *pool, u32 *index)
{
    u32 count = pool->count;
    s32 result;

    if (count >= pool->capacity) {
        result = ber_node_table_grow(pool, (count + 2) * 2);
        if (result != 0) {
            return result;
        }
        count = pool->count;
    }
    *index = count;
    libc_memset(&pool->nodes[pool->count++], 0, sizeof(MenuNode));
    return 0;
}
