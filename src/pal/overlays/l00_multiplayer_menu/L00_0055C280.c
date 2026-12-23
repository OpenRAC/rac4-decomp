/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_L00_0055BDC0(const void *input, const void *key, void *output,
                             const void *parameters, s32 blockCount, s32 keyLength);

s32 func_L00_0055C280__pal(void *buffer, const void *key, const void *parameters, s32 blockCount)
{
    return func_L00_0055BDC0(buffer, key, buffer, parameters, blockCount, 16);
}
