/* cflags:  */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
extern u8 *nav_graph;
extern void copy_aligned(void *, const void *, u32);
extern void *nav_graph_alloc(u32, u8 **, const u8 *);
static inline s32 count(void)
{
    return *(s32 *)(nav_graph + 12324);
}
static inline u8 *values(void)
{
    return (u8 *)*(u32 *)(nav_graph + 12328);
}
/* Reads a count and that many 8-byte edges from the input into the navigation graph at +0x3028,
   allocating the array from the cursor; returns 1 if the allocation fails. */
s32 nav_graph_load_edges(const u8 *src, u8 **cursor, const u8 *end)
{
    s32 i;
    copy_aligned(nav_graph + 12324, src, 4);
    src += 4;
    *(u32 *)(nav_graph + 12328) = (u32)nav_graph_alloc((u32)count() << 3, cursor, end);
    if (!values())
        return 1;
    for (i = 0; i < count(); i++) {
        copy_aligned(values() + ((u32)i << 3), src, 8);
        src += 8;
    }
    return 0;
}
