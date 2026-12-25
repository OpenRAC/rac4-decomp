#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 nav_graph;

extern void copy_aligned(void *, const void *, u32);
extern void *nav_graph_alloc(u32, u8 **, const u8 *);

/* Reads the group count and group records into newly allocated memory; records of version 1 data
   are 8 bytes and get a zero halfword appended. Returns 1 when the memory does not suffice, else
   0. */
s32 nav_graph_load_groups(const u8 *source, u8 **cursor, const u8 *limit) {
    s32 i;
    s32 offset;

    copy_aligned((void *)(nav_graph + 0x300C), source, 4);
    source += 4;
    *(void **)(nav_graph + 0x3010) = nav_graph_alloc(*(s32 *)(nav_graph + 0x300C) * 0xC, cursor, limit);
    if (*(s32 *)(nav_graph + 0x3010) == 0) {
        return 1;
    }
    if (*(s32 *)(nav_graph + 0x300C) <= 0) {
        return 0;
    }
    i = 0;
    offset = 0;
    do {
        if (*(s32 *)(nav_graph + 0x3000) >= 2) {
            copy_aligned((void *)(*(u32 *)(nav_graph + 0x3010) + offset), source, 0xC);
            source += 0xC;
        } else {
            copy_aligned((void *)(*(u32 *)(nav_graph + 0x3010) + offset), source, 8);
            source += 8;
            *(s16 *)(offset + *(s32 *)(nav_graph + 0x3010) + 8) = 0;
        }
        i++;
        offset += 0xC;
    } while (i < *(s32 *)(nav_graph + 0x300C));
    return 0;
}
