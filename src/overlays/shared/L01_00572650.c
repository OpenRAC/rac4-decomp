/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"

typedef struct {
    u8 pad0[8];
    u16 f8;
    u16 fA;
    u16 fC;
} GridState;

typedef struct {
    u8 pad0[0x2E];
    u16 f2E;
} Cell;

extern u16 D_0024B120[];
extern u8 D_0024F120[];

s32 func_L01_00571BD0(u16 bucket, s32 key, u16 *found);

static inline Cell *cell_at(u16 index)
{
    Cell *cells = (Cell *)D_0024F120;
    return cells + index;
}

/* Collect cells inside a circle of the grid, skipping those already marked with the same tag. */
s32 func_L01_00572650(GridState *state, f32 x, f32 y, f32 radius)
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
    f32 limit;
    f32 dx;
    f32 dy;

    colMin = (x - radius) * 0.5f + 0.5f;
    rowMin = (y - radius) * 0.5f + 0.5f;
    colMax = (x + radius) * 0.5f + 0.5f;
    rowMax = (y + radius) * 0.5f + 0.5f;
    limit = radius * radius;
    base = state->f8 << 10;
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
            dx = ((f32)col - 0.5f) * 2.0f - x;
            dy = ((f32)row - 0.5f) * 2.0f - y;
            if (limit <= dx * dx + dy * dy) {
                continue;
            }
            key = col + (row << 9);
            if (func_L01_00571BD0((key & 0x3F) | (((u32)key >> 3) & 0xFC0), key, &found)) {
                if (state->fC == 0xFFFF || cell_at(found)->f2E != state->fC) {
                    D_0024B120[base + state->fA] = found;
                    if (state->fC != 0xFFFF)
                        cell_at(found)->f2E = state->fC;
                    state->fA++;
                }
            }
        }
    }
    return 1;
}
