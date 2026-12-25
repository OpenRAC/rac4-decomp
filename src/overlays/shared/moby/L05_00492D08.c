#include "common.h"

// Return 1 when the object's +0x20 byte is 7 and its linked block's +0x1A8 flag is clear, else 0.
s64 func_L05_00492D08(u8 *obj) {
    u8 *linked;
    s64 result;

    linked = *(u8 **)(obj + 0xAC);
    result = 0;
    if (linked[0x1A8] == 0) {
        s32 t = (obj[0x20] == 7);
        result = t;
    }
    return result;
}
