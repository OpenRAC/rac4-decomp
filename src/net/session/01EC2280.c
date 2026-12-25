#include "common.h"

/* Stores value at offset 0x44 of object and returns 0; returns 2 when value is zero. */
s32 func_01EC2280(void *object, s32 value) {
    s32 result;

    result = 2;
    if (value != 0) {
        *(s32 *)((u8 *)object + 0x44) = value;
        result = 0;
    }
    return result;
}
