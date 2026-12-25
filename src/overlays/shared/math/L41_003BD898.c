#include "common.h"

/* Returns value unless the record linked at arg1+0x20 has a lower value at +0x18 than arg0, in
   which case 0. */
f32 func_L41_003BD898(u8 *arg0, u8 *arg1, f32 value) {
    s32 t;
    f32 result;

    t = *(s32 *)(arg1 + 0x20);
    if (!(*(f32 *)((u8 *)t + 0x18) < *(f32 *)(arg0 + 0x18))) {
        t = 0;
    } else {
        t = 1;
    }
    result = 0.0f;
    if (!(t & 0xFF)) {
        result = value;
    }
    return result;
}
