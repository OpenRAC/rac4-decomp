#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void copy_aligned();
extern u32 nav_graph_alloc(s32 arg0, u32 *arg1, u32 arg2);

extern char *nav_graph;

/* Reads the node pair table (one word per pair: first route and count) into newly allocated
   memory. Returns 1 when the memory does not suffice, else 0. */
s32 nav_graph_load_node_route_index(u8 *source, u32 *cursor, u32 limit) {
    s32 count;
    s32 i;

    copy_aligned(&count, source, 4);
    source += 4;
    *(char **)(nav_graph + 0x3008) = (char *)nav_graph_alloc(count * 4, cursor, limit);
    if (*(char **)(nav_graph + 0x3008) == 0) {
        return 1;
    }
    for (i = 0; i < count; i++) {
        copy_aligned(*(char **)(nav_graph + 0x3008) + i * 4, source, 4);
        source += 4;
    }
    return 0;
}
