#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern u8 *nav_graph;
extern void copy_aligned(void *, const void *, u32);
extern void *nav_graph_alloc(u32, u8 **, const u8 *);
/* Reads the count and 4-byte area exits into newly allocated memory; data older than version 2
   has none. Returns 1 when the memory does not suffice, else 0. */
s32 nav_graph_load_area_exits(const u8 *source, u8 **cursor, const u8 *limit)
{
    s32 i;
    if (*(s32 *)(nav_graph + 0x3000) < 2) {
        *(u8 **)(nav_graph + 0x3038) = 0;
        *(s32 *)(nav_graph + 0x3034) = 0;
        return 0;
    }
    copy_aligned(nav_graph + 0x3034, source, 4);
    source += 4;
    *(u8 **)(nav_graph + 0x3038) = nav_graph_alloc((u32) * (s32 *)(nav_graph + 0x3034) << 2, cursor, limit);
    if (!*(u8 **)(nav_graph + 0x3038))
        return 1;
    for (i = 0; i < *(s32 *)(nav_graph + 0x3034); i++) {
        copy_aligned(*(u8 **)(nav_graph + 0x3038) + i * 4, source, 4);
        source += 4;
    }
    return 0;
}
