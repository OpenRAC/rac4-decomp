/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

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
    u16 a, b, c, d, cost, flags;
} Rec;
typedef struct {
    u8 p0[0x3004];
    Cell *pairs;
    Cell *cells;
    s32 width;
    Grid *grids;
    u8 p3014[4];
    u8 *objects;
    u8 p301C[0x24];
    Rec *recs;
    u8 p3044[4];
    Entry *entries;
} Manager;
extern Manager *nav_graph_short;

/* Finds the cheapest route between nodes of different groups of one area, adding the in-group
   legs at both ends to the route between the groups. Writes the next node, gate and cost, or
   0xFFFF and 0xFFFFFF. */
void nav_graph_find_group_route(u16 from_node, u16 to_node, s32 mask, u16 *next_node, u16 *next_gate, s32 *cost)
{
    u8 *obj1;
    u8 *obj2;
    Cell *pair;
    Rec *rec;
    Rec *rec_end;

    *next_node = 0xFFFF;
    *next_gate = 0xFFFF;
    *cost = 0xFFFFFF;
    obj1 = nav_graph_short->objects + from_node * 32;
    obj2 = nav_graph_short->objects + to_node * 32;
    pair = nav_graph_short->pairs + (*(u16 *)(obj1 + 8) * nav_graph_short->width + *(u16 *)(obj2 + 8));
    rec = (Rec *)((u32)nav_graph_short->recs + (u32)pair->first * 12);
    rec_end = (Rec *)((u32)rec + (u32)pair->count * 12);
    for (; (u32)rec < (u32)rec_end; rec++) {
        if (rec->c == 0xFFFF) {
            continue;
        }
        if (from_node == rec->a) {
            if (to_node == rec->b) {
                s32 c;
                s32 m;
                c = rec->cost;
                c = c > 0xFFFF ? 0xFFFF : c;
                m = rec->flags;
                if (c < *cost && (m & mask) == m) {
                    *next_node = rec->c;
                    *next_gate = rec->d;
                    *cost = c;
                }
            } else {
                Grid *grid;
                Cell *cell;
                Entry *f;
                Entry *f_end;
                grid = (Grid *)((u32)*(u16 *)(obj2 + 8) * 12 + (u32)nav_graph_short->grids);
                cell = nav_graph_short->cells + (grid->offset + (rec->b - grid->first) * grid->count + (to_node - grid->first));
                f = (Entry *)((u32)nav_graph_short->entries + (u32)cell->first * 8);
                f_end = (Entry *)((u32)f + (u32)cell->count * 8);
                for (; (u32)f < (u32)f_end; f++) {
                    s32 c;
                    s32 m;
                    if (f->first == 0xFFFF) {
                        continue;
                    }
                    c = rec->cost + f->cost;
                    c = c > 0xFFFF ? 0xFFFF : c;
                    m = rec->flags | f->flags;
                    if (c < *cost && (m & mask) == m) {
                        *next_node = rec->c;
                        *next_gate = rec->d;
                        *cost = c;
                    }
                }
            }
        } else {
            Grid *grid;
            Cell *cell;
            Entry *e;
            Entry *e_end;
            grid = (Grid *)((u32)*(u16 *)(obj1 + 8) * 12 + (u32)nav_graph_short->grids);
            cell = nav_graph_short->cells + (grid->offset + (from_node - grid->first) * grid->count + (rec->a - grid->first));
            e = (Entry *)((u32)nav_graph_short->entries + (u32)cell->first * 8);
            e_end = (Entry *)((u32)e + (u32)cell->count * 8);
            for (; (u32)e < (u32)e_end; e++) {
                if (e->first == 0xFFFF) {
                    continue;
                }
                if (to_node == rec->b) {
                    s32 c;
                    s32 m;
                    c = e->cost + rec->cost;
                    c = c > 0xFFFF ? 0xFFFF : c;
                    m = e->flags | rec->flags;
                    if (c < *cost && (m & mask) == m) {
                        *next_node = e->first;
                        *next_gate = e->second;
                        *cost = c;
                    }
                } else {
                    Grid *grid2;
                    Cell *cell2;
                    Entry *f;
                    Entry *f_end;
                    grid2 = (Grid *)((u32)*(u16 *)(obj2 + 8) * 12 + (u32)nav_graph_short->grids);
                    cell2 = nav_graph_short->cells + (grid2->offset + (rec->b - grid2->first) * grid2->count + (to_node - grid2->first));
                    f = (Entry *)((u32)nav_graph_short->entries + (u32)cell2->first * 8);
                    f_end = (Entry *)((u32)f + (u32)cell2->count * 8);
                    for (; (u32)f < (u32)f_end; f++) {
                        s32 c;
                        s32 m;
                        if (f->first == 0xFFFF) {
                            continue;
                        }
                        m = f->flags | (e->flags | rec->flags);
                        c = e->cost + rec->cost + f->cost;
                        c = c > 0xFFFF ? 0xFFFF : c;
                        if (c < *cost && (m & mask) == m) {
                            *next_node = e->first;
                            *next_gate = e->second;
                            *cost = c;
                        }
                    }
                }
            }
        }
    }
}
