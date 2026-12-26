#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
extern u8 *nav_graph;
extern void copy_aligned(void *, const void *, u32);
extern void *nav_graph_alloc(u32, u8 **, const u8 *);
static inline s32 count(void)
{
    return *(s32 *)(nav_graph + 0x301C);
}
static inline u8 *values(void)
{
    return (u8 *)*(u32 *)(nav_graph + 0x3020);
}
s32 nav_graph_load_exits(const u8 *input, u8 **cursor, const u8 *end)
{
    s32 i;
    copy_aligned(nav_graph + 0x301C, input, 4);
    input += 4;
    *(u32 *)(nav_graph + 0x3020) = (u32)nav_graph_alloc((u32)count() << 3, cursor, end);
    if (!values())
        return 1;
    for (i = 0; i < count(); i++) {
        copy_aligned(values() + ((u32)i << 3), input, 8);
        input += 8;
    }
    return 0;
}
