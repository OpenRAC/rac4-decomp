/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern void *func_0011A518(void *, s32, u32);

s32 func_L00_00518168(void *state, void *output, s32 *length)
{
    if (func_0011A518(output, 0, 128) == NULL) {
        return 0x2711;
    }
    *length = 128;
    return 0;
}
