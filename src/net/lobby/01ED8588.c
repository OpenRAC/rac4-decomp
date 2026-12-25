/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_01ED8528();

/* Null-checked wrapper of func_01ED8528: returns the next pending field index, or 0xFFFF. */
s32 func_01ED8588(s32 cursor) {
    s32 var_v0;

    var_v0 = 0xFFFF;
    if (cursor != 0) {
        var_v0 = func_01ED8528();
    }
    return var_v0;
}
