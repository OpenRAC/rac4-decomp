/* cflags: @divpad */
#include "common.h"

extern void *func_0048A970(u32 arg0);

/* Looks up the record for id; if there is one, store value at +0x28, set bit 3 of the flags byte, store 1/value at +0x2C and return 1. */
s32 func_0048A2F8(s32 unused, u32 id, f32 value) {
    u8 *obj;
    s32 result = 0;

    obj = func_0048A970(id);
    if (obj != NULL) {
        result = 1;
        *(f32 *)(obj + 0x28) = value;
        obj[7] |= 8;
        *(f32 *)(obj + 0x2C) = 1.0f / value;
    }
    return result;
}
