#include "common.h"

extern s32 func_L01_004E4E50(void *object);

/* Returns 1.0 minus the field ratio of the object's sub-struct, or 1.0 when the callee reports a hit. */
f32 func_L01_004E4E00(void *arg0) {
    u8 *data = *(u8 **)((u8 *)arg0 + 0xAC);
    f32 ret;

    if (func_L01_004E4E50(arg0) != 0) {
        ret = 1.0f;
    } else {
        ret = 1.0f - *(f32 *)(data + 0x50) / (f32) *(s32 *)(data + 0x54);
    }
    return ret;
}
