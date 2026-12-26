#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 *nav_graph;
extern void copy_aligned(void *, const void *, u32);
extern u32 nav_graph_alloc(s32 arg0, u32 *arg1, u32 arg2);

/* reads a count then count 8-byte records from source into a buffer allocated from cursor */
s32 nav_graph_load_exits(const u8 *source, u32 *cursor, u32 limit)
{
    s32 i;

    copy_aligned(nav_graph + 0x301C, source, 4);
    source += 4;
    (*(u32 *)(nav_graph + 0x3020)) = nav_graph_alloc(*(s32 *)(nav_graph + 0x301C) << 3, cursor, limit);
    if ((*(u8 **)(nav_graph + 0x3020)) == 0) {
        return 1;
    }
    for (i = 0; i < (*(s32 *)(nav_graph + 0x301C)); i++) {
        copy_aligned((*(u8 **)(nav_graph + 0x3020)) + (i << 3), source, 8);
        source += 8;
    }
    return 0;
}
