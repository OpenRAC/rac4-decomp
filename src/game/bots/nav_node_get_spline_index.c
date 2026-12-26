#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u16 type;
    u8 pad02[10];
    s32 index;
    u8 pad10[16];
} Entry;

typedef struct {
    u8 pad00[0x3014];
    s32 count;
    Entry *entries;
} Table;

extern u8 *nav_graph;

/* Returns the index held by entry id of the loaded table when the entry is of type 5, otherwise -1. */
s32 nav_node_get_spline_index(u16 id)
{
    Table *table = (Table *)nav_graph;
    Entry *entry;

    if (!table || table->count < id) {
        return -1;
    }
    entry = &table->entries[id];
    if (entry->type != 5) {
        return -1;
    }
    return entry->index;
}
