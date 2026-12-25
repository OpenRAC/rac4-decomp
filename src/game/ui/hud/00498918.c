#include "common.h"

extern u32 D_003D8D30[][4];

/* Returns the palette color, or the default color for negative indices. */
u32 func_00498918(s32 row, s32 column)
{
    if (row < 0 || column < 0) {
        return 0x80000000u;
    }
    return D_003D8D30[row][column];
}
