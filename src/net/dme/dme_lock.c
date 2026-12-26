/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct DmeRuntime DmeRuntime;
struct DmeRuntime {
    char _p0[0x24];
    s32 lock_created;
    u8 runtime_lock[1];
};

s32 dme_lock_enter(void *, s32);
extern DmeRuntime *dme_runtime;

/* Takes the recursive runtime lock. Returns 5 before it exists, otherwise the lock status. */
s32 dme_lock(void) {
    DmeRuntime *runtime = dme_runtime;
    if (runtime->lock_created == 0) {
        return 5;
    }
    return dme_lock_enter(runtime->runtime_lock, 0);
}
