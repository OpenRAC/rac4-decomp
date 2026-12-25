/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

extern s32 D_21D940[];

/* Returns 1 while a background disc read is pending or queued, else 0. */
s32 disc_read_is_busy(void) {
    s32 busy = 0;

    if (D_21D940[1] != 0 || (D_21D940[2] & 1)) {
        busy = 1;
    }
    return busy;
}
