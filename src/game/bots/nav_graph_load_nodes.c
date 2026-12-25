#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 *nav_graph;
extern void copy_aligned(void *, const void *, u32);
extern u8 *nav_graph_alloc(u32, u8 **, const u8 *);

/* Reads the count and 32-byte records of the navigation nodes into newly allocated memory.
   Returns 1 when the memory does not suffice, else 0. */
s32 nav_graph_load_nodes(const u8 *source, u8 **cursor, const u8 *limit)
{
    s32 i;

    copy_aligned(nav_graph + 0x3014, source, 4);
    source += 4;
    (*(u8 **)(nav_graph + 0x3018)) = nav_graph_alloc((u32)(*(s32 *)(nav_graph + 0x3014)) << 5, cursor, limit);
    if ((*(u8 **)(nav_graph + 0x3018)) == 0) {
        return 1;
    }
    for (i = 0; i < (*(s32 *)(nav_graph + 0x3014)); i++) {
        copy_aligned((*(u8 **)(nav_graph + 0x3018)) + (i << 5), source, 32);
        source += 32;
    }
    return 0;
}
