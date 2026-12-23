/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_00409370(void *);

s32 func_004083E0(void *state, s32 arg1, s32 *out)
{
    *out = 0;
    return func_00409370(state);
}
