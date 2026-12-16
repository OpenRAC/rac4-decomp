#include "common.h"

u8 *D_gp_obj = 0;
extern s32 D_002225A8;
extern s32 func_00452D98(s32 *, u8 *, f32, f32);

s32 func_L41_00445648(void) {
    u8 *o = D_gp_obj;

    if (o != 0) {
        u8 *s = *(u8 **)(o + 0xAC);
        if (*(s32 *)(s + 0x80) >= 0) {
            return func_00452D98(&D_002225A8, o + 0x10, 40.0f, *(f32 *)(s + 0x78)) != -1;
        }
    }
    return 0;
}
