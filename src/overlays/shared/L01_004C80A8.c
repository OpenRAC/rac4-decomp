#include "common.h"

// Return 1 when the object's +0x69 byte is 7 and its +0x20 byte is 0xF.
s64 func_L01_004C80A8(u8 *object) {
    s64 result = 0;
    if (*(u8 *)(object + 0x69) == 7) {
        s32 t = *(u8 *)(object + 0x20) == 0xF;
        result = t;
    }
    return result;
}
