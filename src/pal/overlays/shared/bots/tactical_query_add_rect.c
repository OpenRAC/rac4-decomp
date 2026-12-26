#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[8];
    u16 buffer_index;
    u16 cell_count;
    u16 tag;
} TacticalQuery;

typedef struct {
    u8 pad0[0x2E];
    u16 query_tag;
} Cell;

extern u16 tactical_query_cells[];
extern u8 tactical_cells[];

s32 tactical_cell_find(u16 bucket, s32 key, u16 *found);

static inline Cell *cell_at(u16 index)
{
    Cell *cells = (Cell *)tactical_cells;
    return cells + index;
}

/* Adds to a query's buffer the existing tactical map cells in a rectangle, skipping ones already
   tagged by this query. Returns 1. */
s32 tactical_query_add_rect(TacticalQuery *query, f32 min_x, f32 max_x, f32 min_y, f32 max_y)
{
    u16 found;
    s32 base;
    s32 rowMax;
    s32 rowMin;
    s32 colMin;
    s32 colMax;
    s32 row;
    s32 col;
    s32 key;

    colMin = min_x * 0.5f + 0.5f;
    colMax = max_x * 0.5f + 0.5f;
    rowMin = min_y * 0.5f + 0.5f;
    rowMax = max_y * 0.5f + 0.5f;
    base = query->buffer_index << 10;
    if (rowMax > 0x200)
        rowMax = 0x200;
    if (rowMin < 0)
        rowMin = 0;
    if (colMin < 0)
        colMin = 0;
    if (colMax > 0x200)
        colMax = 0x200;

    for (row = rowMin; row <= rowMax; row++) {
        for (col = colMin; col <= colMax; col++) {
            key = col + (row << 9);
            if (tactical_cell_find((key & 0x3F) | (((u32)key >> 3) & 0xFC0), key, &found)) {
                if (query->tag == 0xFFFF || cell_at(found)->query_tag != query->tag) {
                    tactical_query_cells[base + query->cell_count] = found;
                    if (query->tag != 0xFFFF)
                        cell_at(found)->query_tag = query->tag;
                    query->cell_count++;
                }
            }
        }
    }
    return 1;
}
