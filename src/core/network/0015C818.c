/* cflags: -G0 */
#include "common.h"

extern u8 D_00172A38;

/* Returns 1 if the byte at D_00172A38 is nonzero. */
s32 func_0015C818(void) {
    return D_00172A38 != 0;
}
