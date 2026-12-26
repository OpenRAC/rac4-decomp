/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 signal_sema(s32);
extern s32 net_lock_semaphore[];

/* Signals the network lock semaphore when it has been created. */
void net_unlock_mp(void) {
    if (net_lock_semaphore[0] > 0) {
        signal_sema(net_lock_semaphore[0]);
    }
}
