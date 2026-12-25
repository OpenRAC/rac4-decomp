/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 func_00126A90();

/* Writes the current thread ID to out. Returns 0, or 2 for a null pointer. */
s32 dme_current_thread(s32 *out) {
    s32 status;

    status = 2;
    if (out != NULL) {
        *out = func_00126A90();
        status = 0;
    }
    return status;
}
