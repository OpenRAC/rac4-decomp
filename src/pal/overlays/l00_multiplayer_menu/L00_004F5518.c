/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s64 func_L00_005668E8(s32, u8 *, s32, s32);
extern s32 *func_L00_00566730(void);
extern s32 func_L00_004F58C0(s32);

// Passes size bytes of buf to func_L00_005668E8 in pieces until it takes none; returns
// how many bytes it took, or the converted error code if a call fails.
s32 func_L00_004F5518(s32 arg0, u8 *buf, s32 size)
{
    s32 left;
    s32 n;

    for (left = size; left > 0; ) {
        n = func_L00_005668E8(arg0, buf, left, 0);
        if (n < 0) {
            return func_L00_004F58C0(*func_L00_00566730());
        }
        if (n == 0) {
            break;
        }
        left -= n;
        buf += n;
    }
    return size - left;
}
