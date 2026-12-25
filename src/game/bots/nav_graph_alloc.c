/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

/* Takes the next size bytes (rounded up to 16) from a bump allocator. Returns the old cursor, or
   0 when the new one reaches the limit. */
u32 nav_graph_alloc(s32 size, u32 *cursor, u32 limit) {
    u32 new_cursor;
    u32 block;

    block = *cursor;
    new_cursor = block + ((size + 0xF) & ~0xF);
    *cursor = new_cursor;
    return (new_cursor >= limit) ? 0U : block;
}
