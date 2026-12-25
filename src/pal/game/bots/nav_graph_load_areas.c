#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
extern u32 *nav_graph;
extern void *nav_graph_alloc(u32, u8 **, const u8 *);
extern void copy_aligned(void *, const void *, u32);
/* Reads the count and 12-byte area records into newly allocated memory. Data older than version
   2 gets one area that covers all groups. Returns 1 when the memory does not suffice, else 0. */
s32 nav_graph_load_areas(const u8 *source, u8 **cursor, const u8 *limit)
{
    u32 *state = nav_graph;
    void *result;
    s32 count;
    u32 offset;
    if ((s32)state[0xC00] < 2) {
        result = nav_graph_alloc(12, cursor, limit);
        nav_graph[0xC0C] = (u32)result;
        if (!nav_graph[0xC0C])
            return 1;
        nav_graph[0xC0B] = 1;
        *(u16 *)nav_graph[0xC0C] = 0;
        *(u16 *)(nav_graph[0xC0C] + 2) = *(u16 *)((u8 *)nav_graph + 0x300C);
        *(u16 *)(nav_graph[0xC0C] + 4) = 0;
        *(u16 *)(nav_graph[0xC0C] + 6) = 0;
        *(u16 *)(nav_graph[0xC0C] + 8) = 0;
        return 0;
    }
    copy_aligned(&state[0xC0B], source, 4);
    source += 4;
    result = nav_graph_alloc(nav_graph[0xC0B] * 12, cursor, limit);
    nav_graph[0xC0C] = (u32)result;
    if (!nav_graph[0xC0C])
        return 1;
    count = 0;
    if (count >= (s32)nav_graph[0xC0B])
        return 0;
    offset = 0;
    do {
        copy_aligned((void *)(nav_graph[0xC0C] + offset), source, 12);
        source += 12;
        offset += 12;
        ++count;
    } while (count < (s32)nav_graph[0xC0B]);
    return 0;
}
