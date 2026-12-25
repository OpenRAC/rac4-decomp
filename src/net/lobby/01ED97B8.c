/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 f0; char _p4[0x2C]; } E;
extern E D_001B7948[];
/* Returns the index of the next slot at or after i that is in use and selected by mask, or 32. */
s32 func_01ED97B8(u32 mask, s32 start) {
    for (; start < 32; start++) {
        if (D_001B7948[start].f0 != 0 && (mask & (1 << start))) {
            return start;
        }
    }
    return 32;
}
