#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u16 type;
    u8 pad[10];
    s32 index;
    u8 rest[16];
} Entry;
typedef struct {
    u8 pad[0x3014];
    s32 count;
    Entry *entries;
} Table;
extern u8 *nav_graph;
s32 nav_node_get_spline_index(u16 id) {
    Table *t = (Table *)nav_graph;
    Entry *e;
    if (!t || t->count < id)
        return -1;
    e = &t->entries[id];
    if (e->type != 5)
        return -1;
    return e->index;
}
