/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

s32 delete_sema(s32);
s32 mc_sync(s32, s32, s32);
extern s32 mc_semaphore[];
extern s32 mc_done_semaphore[];

/* Waits for the last card command and deletes the library's semaphores. Returns 1. */
s32 mc_exit(void) {
    if (mc_semaphore[0] >= 0) {
        mc_sync(0, 0, 0);
        delete_sema(mc_semaphore[0]);
        mc_semaphore[0] = -1;
        delete_sema(mc_done_semaphore[0]);
    }
    return 1;
}
