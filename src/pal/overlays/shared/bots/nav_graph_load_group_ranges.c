/* cflags:  */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
extern u8 *nav_graph;
extern void copy_aligned(void *, const void *, u32);
extern void *nav_graph_alloc(u32, u8 **, const u8 *);
static inline u32 *values(void)
{
    return (u32 *)*(u32 *)(nav_graph + 0x3004);
}
/* Reads a count and that many 4-byte group-pair ranges from the input into the navigation graph
   at +0x3004, allocating the array from the cursor; returns 1 if the allocation fails. */
s32 nav_graph_load_group_ranges(const u8 *src, u8 **cursor, const u8 *end)
{
    s32 count;
    s32 i;
    copy_aligned(&count, src, 4);
    src += 4;
    *(u32 *)(nav_graph + 0x3004) = (u32)nav_graph_alloc((u32)count << 2, cursor, end);
    if (!values())
        return 1;
    for (i = 0; i < count; i++) {
        copy_aligned(values() + i, src, 4);
        src += 4;
    }
    return 0;
}
