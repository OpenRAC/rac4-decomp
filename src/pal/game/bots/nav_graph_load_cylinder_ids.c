#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern u8 *nav_graph;
extern void copy_aligned(void *, const void *, u32);
extern void *nav_graph_alloc(u32, u8 **, const u8 *);
/* Reads the list of cylinder indices that tube nodes refer to into newly allocated memory.
   Returns 1 when the memory does not suffice, else 0. */
s32 nav_graph_load_cylinder_ids(const u8 *source, u8 **cursor, const u8 *limit)
{
    s32 i;
    copy_aligned(nav_graph + 0x306C, source, 4);
    source += 4;
    *(u8 **)(nav_graph + 0x3070) = nav_graph_alloc((u32) * (s32 *)(nav_graph + 0x306C) << 2, cursor, limit);
    if (!*(u8 **)(nav_graph + 0x3070))
        return 1;
    for (i = 0; i < *(s32 *)(nav_graph + 0x306C); i++) {
        copy_aligned(*(u8 **)(nav_graph + 0x3070) + i * 4, source, 4);
        source += 4;
    }
    return 0;
}
