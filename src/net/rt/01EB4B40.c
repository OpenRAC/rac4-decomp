/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_01EB4B60();

/* Calls func_01EB4B60 and returns 0; probably registers the platform socket services. */
s32 func_01EB4B40(void) {
    func_01EB4B60();
    return 0;
}
