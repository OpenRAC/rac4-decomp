/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct { s32 f0, used, f8, last_offset; } XmlPoolBlock;
XmlPoolBlock *xml_pool_find_block(s32, u32);
/* Carves size bytes (rounded to 8) out of the pool and returns them, or null. */
void *xml_pool_alloc(s32 pool, u32 size) {
    XmlPoolBlock *block;
    s32 offset;
    if (size < 8) {
        size = 8;
    }
    size = size - (size & 7) + 8;
    block = xml_pool_find_block(pool, size);
    if (block == 0) {
        return 0;
    }
    offset = block->used;
    block->last_offset = offset;
    block->used = offset + size;
    return (char *)block + offset + 0x14;
}
