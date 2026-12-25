/* cflags: -G0 */
#include "common.h"

extern u32 func_01EED8A4(s32, s32, s32);

/* Returns 1 if func_01EED8A4(x, 17, 17) is nonzero, else 0. */
s32 func_00156528(s32 x) {
    return func_01EED8A4(x, 0x11, 0x11) != 0;
}
