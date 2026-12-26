#include "common.h"
#include "names/levels.h"

extern s32 func_0069CC48(s32, s32, s32);

// Run func_0069CC48 on the handles at +0x14 and +0x60 (those that are set) with
// the two parameters; return 1 when either call returned nonzero.
s32 mp_toggle_row_set_flags(u8 *object, s32 param_a, s32 param_b) {
    s32 result = 0;
    s32 value = *(s32 *)(object + 0x14);
    if (value != 0) result = func_0069CC48(value, param_a, param_b);
    value = *(s32 *)(object + 0x60);
    if (value != 0) result |= func_0069CC48(value, param_a, param_b);
    return result != 0;
}
