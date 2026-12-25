#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
extern u8 *nav_graph;
extern void copy_aligned(void *, const void *, u32);
extern void *nav_graph_alloc(u32, u8 **, const u8 *);
static inline u32 *values(void)
{
    return (u32 *)*(u32 *)(nav_graph + 0x3004);
}
/* Reads the group pair table (one word per pair: first route and count) into newly allocated
   memory. Returns 1 when the memory does not suffice, else 0. */
s32 nav_graph_load_group_route_index(const u8 *input, u8 **cursor, const u8 *end)
{
    s32 count;
    s32 i;
    copy_aligned(&count, input, 4);
    input += 4;
    *(u32 *)(nav_graph + 0x3004) = (u32)nav_graph_alloc((u32)count << 2, cursor, end);
    if (!values())
        return 1;
    for (i = 0; i < count; i++) {
        copy_aligned(values() + i, input, 4);
        input += 4;
    }
    return 0;
}
