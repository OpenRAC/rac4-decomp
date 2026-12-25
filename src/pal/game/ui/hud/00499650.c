#include "common.h"

extern u32 D_003D8D90[][4];

/* Returns the color for a row and column, or the default for negative indices. */
u32 func_00499650(s32 row, s32 column)
{
    if (row < 0 || column < 0) {
        return 0x80000000u;
    }
    return D_003D8D90[row][column];
}
