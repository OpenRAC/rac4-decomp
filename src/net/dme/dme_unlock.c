/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"
extern s32 dme_runtime[];

s32 dme_lock_release(s32, s32);

/* Releases one level of the runtime lock. */
s32 dme_unlock(void) {
    return dme_lock_release(dme_runtime[0] + 0x28, 0);
}
