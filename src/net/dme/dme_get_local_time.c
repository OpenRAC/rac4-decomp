/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 func_01EA0BD0();

/* Writes the local timer reading to out. Returns 0, or 0x17 for null. */
s32 dme_get_local_time(s32 *out) {
    s32 status;

    status = 0x17;
    if (out != NULL) {
        *out = func_01EA0BD0();
        status = 0;
    }
    return status;
}
