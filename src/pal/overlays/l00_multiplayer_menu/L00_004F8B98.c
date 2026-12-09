/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_004BC898. */
s32 func_L00_004F8B98(const u64 *left, const u64 *right)
{
    return *left - *right;
}
