/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 disc_read_request_short[];

/* Returns 1 while a background disc read is pending or queued, else 0. */
s32 disc_read_is_busy(void) {
    s32 busy = 0;

    if (disc_read_request_short[1] != 0 || (disc_read_request_short[2] & 1)) {
        busy = 1;
    }
    return busy;
}
