/* cflags: -ffast-math @divpad */
#include "common.h"

extern s32 D_00222D14;
extern s32 func_L01_004CA338(s32 owner, s32 *list);
// Fraction of the four slots whose object holds a list, clamped to [0, 1].
f32 func_L01_004CA158(u8 *a) {
    s32 *slots;
    s32 *p;
    s32 i;
    s32 total;
    u8 *obj;
    f32 r;
    slots = *(s32 **)(a + 0xAC);
    total = 0;
    p = slots;
    for (i = 3; i >= 0;) {
        if (*p != -1) {
            obj = (u8 *)D_00222D14 + (*p << 8);
            if (!obj) {
                i--;
                p++;
                continue;
            }
            if (*(s16 *)(obj + 0xBC) == 0x2037 && *(s32 *)(obj + 0xAC) != 0) {
                total += func_L01_004CA338((s32)a, *(s32 **)(obj + 0xAC));
            }
        }
        i--;
        p++;
    }
    r = (f32)total / *(f32 *)((u8 *)slots + 0x60);
    r = r < 1.0f ? r : 1.0f;
    r = r > 0.0f ? r : 0.0f;
    return r;
}
