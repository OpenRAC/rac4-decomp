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

extern u16 D_0024B220[];
extern u8 D_0024F220[];

s32 func_L01_005747C8(u16 bucket, s32 key, u16 *found);

static inline Cell *cell_at(u16 index)
{
    Cell *cells = (Cell *)D_0024F220;
    return cells + index;
}

/* Collect cells in a rectangle, skipping those already marked with the same tag. */
s32 func_L01_005754A0(GridState *state, f32 x0, f32 x1, f32 y0, f32 y1)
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

    colMin = x0 * 0.5f + 0.5f;
    colMax = x1 * 0.5f + 0.5f;
    rowMin = y0 * 0.5f + 0.5f;
    rowMax = y1 * 0.5f + 0.5f;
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
            key = col + (row << 9);
            if (func_L01_005747C8((key & 0x3F) | (((u32)key >> 3) & 0xFC0), key, &found)) {
                if (state->fC == 0xFFFF || cell_at(found)->f2E != state->fC) {
                    D_0024B220[base + state->fA] = found;
                    if (state->fC != 0xFFFF)
                        cell_at(found)->f2E = state->fC;
                    state->fA++;
                }
            }
        }
    }
    return 1;
}
