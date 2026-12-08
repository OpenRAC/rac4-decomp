/* Not matched: PAL SCES_532.85.
 * BYTES 16/596 (8 words differ), same size.
 * The two add.s for the column bounds are swapped, and GCC folds +0x2E into the D_24F120 base
 * (addiu sym+0x2E; lhu 0(v0)) where retail keeps the base and uses lhu/sh 0x2E(v0); that also
 * reorders the loop setup (sll $s5 and the D_0024B120 address).
 * Reproduce: python3 tools/check_func.py --version pal func_L01_00575248 nonmatching/pal/shared/func_L01_00575248.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[8];
    u16 f8;
    u16 fA;
    u16 fC;
} Type2;

extern u16 D_0024B120[];
typedef struct {
    u8 pad0[0x2E];
    u16 f2E;
} Type3;

extern Type3 D_24F120[];

s32 func_L01_005747C8(u16 bucket, s32 key, u16 *found);

/* Collects every hashed 2-unit grid cell whose centre lies inside the circle (x, y, radius). */
s32 func_L01_00575248(Type2 *state, f32 x, f32 y, f32 radius)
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
    f32 r2;
    f32 dy;
    f32 dx;

    rowMin = (y - radius) * 0.5f + 0.5f;
    rowMax = (y + radius) * 0.5f + 0.5f;
    colMin = (x - radius) * 0.5f + 0.5f;
    colMax = (x + radius) * 0.5f + 0.5f;
    r2 = radius * radius;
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
            dy = ((f32)row - 0.5f) * 2.0f - y;
            dx = ((f32)col - 0.5f) * 2.0f - x;
            if (dx * dx + dy * dy >= r2)
                continue;
            key = col + (row << 9);
            if (func_L01_005747C8((key & 0x3F) | (((u32)key >> 3) & 0xFC0), key, &found)) {
                if (state->fC == 0xFFFF || D_24F120[found].f2E != state->fC) {
                    D_0024B120[base + state->fA] = found;
                    if (state->fC != 0xFFFF)
                        D_24F120[found].f2E = state->fC;
                    state->fA++;
                }
            }
        }
    }
    return 1;
}
