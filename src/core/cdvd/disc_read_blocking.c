/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 disc_read_wait(s32);
u32 disc_read_start();

/* Starts a disc read and waits for it to finish. Returns what the start returned. */
u32 disc_read_blocking(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6) {
    u32 result;

    result = disc_read_start();
    disc_read_wait(1);
    return result;
}
