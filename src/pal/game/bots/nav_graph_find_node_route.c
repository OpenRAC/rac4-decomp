#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u16 first, count, offset;
    u8 rest[6];
} Grid;
typedef struct {
    u16 first;
    s16 count;
} Cell;
typedef struct {
    u16 first, second, cost, flags;
} Entry;
typedef struct {
    u8 p0[0x3008];
    Cell *cells;
    u8 p300C[4];
    Grid *grids;
    u8 p3014[4];
    u8 *objects;
    u8 p301C[0x2C];
    Entry *entries;
} Manager;
extern Manager *nav_graph;
/* Finds, among the stored routes between two nodes of one group, the cheapest one whose flags
   are all in the mask. Writes its next node, gate and cost, or 0xFFFF and 0xFFFFFF. */
void nav_graph_find_node_route(s32 from_node, s32 to_node, s32 mask, u16 *next_node, u16 *next_gate, s32 *cost)
{
    Manager *manager;
    Grid *grid;
    typedef struct {
        u8 p0[8];
        u16 grid;
        u8 pA[22];
    } Object;
    Object *object;
    Cell *cell;
    Entry *entry;
    u32 end;
    u32 index;
    *next_node = 0xFFFF;
    *next_gate = 0xFFFF;
    *cost = 0xFFFFFF;
    from_node &= 0xFFFF;
    manager = nav_graph;
    to_node &= 0xFFFF;
    object = (Object *)((u32)manager->objects + (u32)from_node * 32);
    grid = (Grid *)((u32)object->grid * 12 + (u32)manager->grids);
    index = grid->offset + (from_node - grid->first) * grid->count + (to_node - grid->first);
    cell = (Cell *)((u32)manager->cells + index * 4);
    entry = (Entry *)((u32)manager->entries + (u32)cell->first * 8);
    end = (u32)entry + (u32)cell->count * 8;
    while ((u32)entry < end) {
        if ((s32)entry->cost < *cost && entry->first != 0xFFFF && (entry->flags & mask) == entry->flags) {
            *next_node = entry->first;
            *next_gate = entry->second;
            *cost = entry->cost;
        }
        entry = (Entry *)((u32)entry + 8);
    }
}
