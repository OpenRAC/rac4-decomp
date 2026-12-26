/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

s32 get_thread_id();

/* Writes the current thread ID to out. Returns 0, or 2 for a null pointer. */
s32 dme_current_thread(s32 *out) {
    s32 status;

    status = 2;
    if (out != NULL) {
        *out = get_thread_id();
        status = 0;
    }
    return status;
}
