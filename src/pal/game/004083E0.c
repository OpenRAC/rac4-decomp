/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_00409370__pal(void *);

s32 func_004083E0__pal(void *state, s32 arg1, s32 *out)
{
    *out = 0;
    return func_00409370__pal(state);
}
