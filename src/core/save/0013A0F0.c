/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

s32 func_00126BB0(s32);
s32 mc_sync(s32, s32, s32);
extern s32 mc_semaphore[];
extern s32 mc_done_semaphore[];

/* Waits for the last card command and deletes the library's semaphores. Returns 1. */
s32 func_0013A0F0(void) {
    if (mc_semaphore[0] >= 0) {
        mc_sync(0, 0, 0);
        func_00126BB0(mc_semaphore[0]);
        mc_semaphore[0] = -1;
        func_00126BB0(mc_done_semaphore[0]);
    }
    return 1;
}
