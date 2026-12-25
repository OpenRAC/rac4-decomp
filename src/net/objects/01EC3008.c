/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 dme_buffer_free();

/* Calls `dme_buffer_free` and returns 0. */
s32 func_01EC3008(void) {
    dme_buffer_free();
    return 0;
}
