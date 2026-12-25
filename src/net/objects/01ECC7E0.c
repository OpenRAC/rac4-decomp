/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01EC98E8(s32, s32, s32, s32);
extern s32 func_01ECB358(s32, s32, s32);

/* Looks up shared object `object_id` and sends its pending field changes; returns the send result. */
s32 func_01ECC7E0(s32 object_id, s32 arg1, s32 arg2, s32 arg3)
{
    return func_01ECB358(func_01EC98E8(object_id, arg1, arg2, arg3), 0, 0);
}
