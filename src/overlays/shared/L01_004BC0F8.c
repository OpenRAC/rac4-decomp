#include "common.h"

// Return 1 when the +0x258 byte of the linked +0xAC object is 0 and the object's +0x20 byte is 9, else 0.
s64 func_L01_004BC0F8(u8 *object) {
    s64 result = 0;
    if (*(u8 *)(*(u8 **)(object + 0xAC) + 0x258) == 0) {
        s32 t = object[0x20] == 9;
        result = t;
    }
    return result;
}
