/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

extern s32 func_003FE8B0(s32, s32 *, s32);
extern s32 func_003FE6F0(s32, s32, s32);

s32 func_003FD400__pal(s32 method, s32 object, const s32 *type)
{
    s32 buffer;
    s32 value = *type;
    s32 result;

    if (value != 0x14) {
        return 0x21D;
    }
    result = func_003FE8B0(object, &buffer, 8);
    if (result == 0) {
        *(s32 *)buffer = value;
        return func_003FE6F0(object, method, buffer);
    }
    return result;
}
