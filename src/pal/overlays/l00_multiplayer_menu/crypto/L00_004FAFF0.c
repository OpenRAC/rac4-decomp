/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_004BECF0. */
extern s32 (*D_L00_00498E1C)(s32 *, s32, s32, const char *, s32) __attribute__((section(".data")));
extern s32 func_L00_004FAFC0(s32, s32, const char *, s32);

s32 func_L00_004FAFF0(s32 *counter, s32 delta, s32 group, const char *file, s32 line)
{
    s32 result;
    if (D_L00_00498E1C != NULL) {
        result = D_L00_00498E1C(counter, delta, group, file, line);
    } else {
        if (func_L00_004FAFC0(9, group, file, line) == 0) {
            result = -1;
        } else {
            result = *counter + delta;
            *counter = result;
            if (func_L00_004FAFC0(10, group, file, line) == 0) {
                result = -1;
            }
        }
    }
    return result;
}
