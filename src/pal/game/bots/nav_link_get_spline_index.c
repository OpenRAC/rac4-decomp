#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u16 kind, pad;
    int value;
} Entry;
typedef struct {
    u8 pad[0x3024];
    int count;
    Entry *items;
} Table;
extern u8 *nav_graph;
int nav_link_get_spline_index(u16 index) {
    Table *t = (Table *)nav_graph;
    Entry *e;
    if (!t || t->count < index)
        return -1;
    e = (Entry *)((u32)(index * sizeof(Entry)) + (u32)t->items);
    if (e->kind != 0x100)
        return -1;
    return e->value;
}
