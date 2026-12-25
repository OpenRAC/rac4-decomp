#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
extern u8 *nav_graph;
extern void copy_aligned(void *, const void *, u32);
extern void *nav_graph_alloc(u32, u8 **, const u8 *);
static inline s32 count(void)
{
    return *(s32 *)(nav_graph + 0x303C);
}
static inline u8 *values(void)
{
    return (u8 *)*(u32 *)(nav_graph + 0x3040);
}
/* Reads the count and 12-byte routes between groups into newly allocated memory. Returns 1 when
   the memory does not suffice, else 0. */
s32 nav_graph_load_group_routes(const u8 *source, u8 **cursor, const u8 *end)
{
    s32 i;
    copy_aligned(nav_graph + 0x303C, source, 4);
    source += 4;
    *(u32 *)(nav_graph + 0x3040) = (u32)nav_graph_alloc((u32)count() * 12u, cursor, end);
    if (!values())
        return 1;
    for (i = 0; i < count(); i++) {
        copy_aligned(values() + ((u32)i * 12u), source, 12);
        source += 12;
    }
    return 0;
}
