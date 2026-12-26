/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_00518150). */
typedef struct {
    u8 data[0x28];
} BerNode;

typedef struct {
    u32 count;
    u32 cap;
    BerNode *items;
} BerNodeTable;

extern s32 ber_node_table_grow(BerNodeTable *, s32);
extern void libc_memset(void *, s32, s32);

/* Takes the next free node from the node table, growing it if needed, clears it and stores its
   index. Returns 0 or an error. */
s32 ber_node_alloc(BerNodeTable *pool, s32 *index) {
    s32 status;
    if (pool->count >= pool->cap) {
        status = ber_node_table_grow(pool, (pool->count + 2) * 2);
        if (status != 0) {
            return status;
        }
    }
    *index = pool->count;
    libc_memset(&pool->items[pool->count++], 0, 0x28);
    return 0;
}
