/* cflags: -ffast-math */
#include "common.h"

extern f32 func_L00_005B75E0(void *, s32, f32);
extern void func_L00_005BADE8(void *, void *, s32, void *, f32);
extern s32 D_0021DDB8;

// Evaluate a periodic parameter for active list items, clamp it, and apply it via func_L00_005BADE8.
void func_L01_005589E0(void *arg0, u8 *list, void *arg2) {
    s32 i;
    s32 step = *(s32 *)list / *(s32 *)(list + 0xA4);

    for (i = 0; i < *(s32 *)(list + 0xA4); i++) {
        u8 *item = ((u8 **)(list + 0x10))[i];
        if (item[0xB] == 0) {
            s32 period = *(s32 *)list;
            f32 t = ((f32)((D_0021DDB8 + *(s32 *)(list + 4) + i * step) % period) / (f32)period) * *(f32 *)(list + 0x90);
            f32 val = func_L00_005B75E0(arg0, *(s32 *)(list + 8), t) * *(f32 *)(list + 0x94) + *(f32 *)(list + 0x98);
            val = val > *(f32 *)(list + 0xA0) ? *(f32 *)(list + 0xA0) : val;
            val = val < *(f32 *)(list + 0x9C) ? *(f32 *)(list + 0x9C) : val;
            func_L00_005BADE8(arg0, item, 0, arg2, val);
        }
    }
}
