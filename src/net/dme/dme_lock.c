/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x24];
    s32 f24;
    u8 f28[1];
};

s32 dme_lock_enter(void *, s32);
extern Type1 *dme_runtime;

/* Takes the recursive runtime lock. Returns 5 before it exists, otherwise the lock status. */
s32 dme_lock(void) {
    Type1 *runtime = dme_runtime;
    if (runtime->f24 == 0) {
        return 5;
    }
    return dme_lock_enter(runtime->f28, 0);
}
