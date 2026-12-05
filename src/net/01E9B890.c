/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_0011A370(u8 *, u8 *, s32);

// Checks the room left in the object at arg0 and copies arg4 bytes from arg2 + arg3 * 4 to arg1 when it fits; returns 0 or -0x21F.
s32 func_01E9B890(void *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 room = *(s32 *)((u8 *)arg0 + 0x30) - arg3 * 4;

    if (arg1 == 0) {
        return 0;
    }
    if (arg4 < 0 || room < arg4) {
        return -0x21F;
    }
    func_0011A370(arg1, (u8 *)(arg3 * 4 + arg2), arg4);
    return 0;
}
