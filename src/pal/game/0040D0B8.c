/* cflags: @ee296 -O2 -G0 */
#include "common.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_0050F538. */
extern s32 func_0040D138__pal(s32, s32, s32, s32, s32, s32 *, s32, void **);
extern void func_00403440(void *);

s32 func_0040D0B8__pal(s32 first, s32 second, s32 third, s32 fourth, s32 *output, s32 flags)
{
    s32 value;
    void *record = NULL;
    s32 result;

    result = func_0040D138__pal(first, second, third, fourth, 0, &value, flags, &record);
    if (record != NULL) {
        func_00403440(record);
    }
    if (result != 0) {
        return result;
    }
    if (output != NULL) {
        *output = value;
    }
    return 0;
}
