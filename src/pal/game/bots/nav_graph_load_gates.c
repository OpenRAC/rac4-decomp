#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
extern u8 *nav_graph;
extern void copy_aligned(void *, const void *, u32);
extern u8 *nav_graph_alloc(u32, u8 **, const u8 *);
/* Reads the count and 8-byte gate records into newly allocated memory. Returns 1 when the memory
   does not suffice, else 0. */
s32 nav_graph_load_gates(const u8 *source, u8 **cursor, const u8 *limit)
{
    s32 i;
    copy_aligned(nav_graph + 0x3024, source, 4);
    source += 4;
    *(u8 **)(nav_graph + 0x3028) = nav_graph_alloc((u32) * (s32 *)(nav_graph + 0x3024) << 3, cursor, limit);
    if (!*(u8 **)(nav_graph + 0x3028))
        return 1;
    for (i = 0; i < *(s32 *)(nav_graph + 0x3024); i++) {
        copy_aligned(*(u8 **)(nav_graph + 0x3028) + (i << 3), source, 8);
        source += 8;
    }
    return 0;
}
