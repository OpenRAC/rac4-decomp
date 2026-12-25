#include "common.h"

extern s32 D_31CCC4[];
/* Returns whether the entry of the given row (the selected row when the argument is negative)
   has a nonzero type. */
s32 func_004D5898(s32 row) {
    u8 *base;
    s32 var_a0;
    u8 *row_ptr;

    base = (u8 *)D_31CCC4;
    var_a0 = row;
    if (var_a0 < 0) {
        var_a0 = *(s32 *)(base + 0x54);
        row_ptr = NULL;
        if (var_a0 < 0) {
            goto done;
        }
    }
    row_ptr = *(u8 **)(base + 0x34) + var_a0 * 0x18;
done:
    return **(s32 **)(row_ptr + 8) != 0;
}
