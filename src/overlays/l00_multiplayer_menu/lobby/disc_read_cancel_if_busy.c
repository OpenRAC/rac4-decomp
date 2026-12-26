/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

s32 disc_read_cancel();
s32 disc_read_is_busy();

/* Calls `disc_read_cancel` when a disc read is busy. */
void disc_read_cancel_if_busy(void) {
    if (disc_read_is_busy() != 0) {
        disc_read_cancel();
    }
}
