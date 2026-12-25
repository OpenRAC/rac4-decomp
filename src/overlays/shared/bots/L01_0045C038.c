#include "common.h"

// Return 1 when the +0x618 byte of the linked +0xAC object is 1 and its +0x600 word is not -1, else 0.
s64 func_L01_0045C038(u8 *object) {
    s64 result;

    object = *(u8 **)(object + 0xAC);
    result = 0;
    if (*(u8 *)(object + 0x618) == 1) {
        s32 t = *(s32 *)(object + 0x600) != -1;
        result = t;
    }
    return result;
}
