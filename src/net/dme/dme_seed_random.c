/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_stir_random_pool(s32, s32, s32, s32, s32, s32, s32, s32);

/* Seeds the random generator through the platform initializer before transport IDs are drawn. */
s32 dme_seed_random(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return dme_stir_random_pool(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}
