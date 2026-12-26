#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u16 kind;
    u16 pad02;
    s32 value;
} Entry;

typedef struct {
    u8 pad00[0x3024];
    s32 count;
    Entry *items;
} Table;

extern u8 *nav_graph;

/* Returns the value of item index of the loaded table when the item is of kind 0x100, otherwise -1. */
s32 nav_link_get_spline_index(u16 index)
{
    Table *table = (Table *)nav_graph;
    Entry *entry;

    if (!table || table->count < index) {
        return -1;
    }
    entry = (Entry *)((u32)(index * sizeof(Entry)) + (u32)table->items);
    if (entry->kind != 0x100) {
        return -1;
    }
    return entry->value;
}
