/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/pal/net.h"

/* Report whether the word state satisfies the nonempty enabled condition. */
s32 dme_ring_is_wrapped(u32 *arg0, s32 *arg1) {
    s32 result = 2;
    s32 nonnull = (arg0 != 0);

    if (arg0 != 0 && arg1 != 0) {
        u32 value = arg0[0];
        if (value < arg0[1]) {
            *arg1 = 0;
        } else if (arg0[3] == 0) {
            *arg1 = 0;
        } else if (value == 0) {
            *arg1 = 0;
        } else {
            *arg1 = nonnull;
        }
        result = 0;
    }
    return result;
}
