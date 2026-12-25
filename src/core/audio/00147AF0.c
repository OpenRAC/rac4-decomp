/* cflags: -O2 -G8 -mno-check-zero-division */
#include "common.h"
#include "assert.h"

/* voice_end_mode_three: Assert at the mode 3 exit hook for handle. The fallback return is 0. */
s32 func_00147AF0(void *handle) {
    ASSERT(0);
    return 0;
}
