/* cflags: -O2 -G8 -mno-check-zero-division */
#include "common.h"
#include "assert.h"

/* voice_begin_mode_three: Assert at the mode 3 entry hook for handle. The fallback return is 0. */
s32 func_00147AE0(void *handle) {
    ASSERT(0);
    return 0;
}
