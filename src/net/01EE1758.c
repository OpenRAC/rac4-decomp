/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_0011A2DC(const void *, const void *, s32);

s32 func_01EE1758(s32 *key, s32 *issuer)
{
    return func_0011A2DC(key, issuer, 16);
}
