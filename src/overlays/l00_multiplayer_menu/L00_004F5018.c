/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 *func_00566230();
extern s64 func_005663E8(s32, s32, s32, s32);
extern s32 func_L00_004F53C0(s32);

/* Repeats reads until the requested length, EOF, or an error. */
s32 func_L00_004F5018(s32 arg0, s32 arg1, s32 arg2)
{
    s32 remaining = arg2;

    while (remaining > 0) {
        s32 n = func_005663E8(arg0, arg1, remaining, 0);
        if (n < 0) {
            return func_L00_004F53C0(*func_00566230());
        }
        arg1 += n;
        if (n == 0) {
            break;
        }
        remaining -= n;
    }

    return arg2 - remaining;
}
