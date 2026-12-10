/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern void *func_0011A518(void *, s32, u32);

s32 func_L00_005181B0(void *state, const void *input, s32 length, void *output, s32 *outLength)
{
    if (func_0011A518(output, 0, 256) == NULL) {
        return 0x2711;
    }
    *outLength = 256;
    return 0;
}
