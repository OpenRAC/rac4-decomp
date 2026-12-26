/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern int create_sema();
extern s32 wait_sema(s32);
extern s32 net_lock_semaphore[];
extern s32 str_sce_insock_block_sema[];

// Open the handle in `net_lock_semaphore` when it is unset, then return 0 if `wait_sema` accepts it, else -1.
s32 net_lock(void) {
    s32 buf[6];
    s32 temp_v0;

    if (net_lock_semaphore[0] < 0) {
        buf[2] = 1;
        buf[5] = (s32)str_sce_insock_block_sema;
        buf[1] = 1;
        temp_v0 = create_sema(buf);
        net_lock_semaphore[0] = temp_v0;
        if (temp_v0 < 0) {
            return -1;
        }
    }
    return (wait_sema(net_lock_semaphore[0]) > -1) ? 0 : -1;
}
