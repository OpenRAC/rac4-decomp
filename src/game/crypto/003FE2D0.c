/* cflags: @ee296 -O2 -G0 */
#include "common.h"

/* Report the context size for a 20-round setup. */
s32 func_003FE2D0(u32 *size, void *unused, const s32 *rounds)
{
    if (*rounds != 20) {
        return 9;
    }
    *size = 196;
    return 0;
}
