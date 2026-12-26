/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 dme_get_clock_ms();

/* Writes the local timer reading to out. Returns 0, or 0x17 for null. */
s32 dme_get_local_time(s32 *out) {
    s32 status;

    status = 0x17;
    if (out != NULL) {
        *out = dme_get_clock_ms();
        status = 0;
    }
    return status;
}
