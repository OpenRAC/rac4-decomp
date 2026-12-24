/* cflags: @divpad */
/* PAL version of func_L01_0046CF50: frame counts for 50 Hz. */
#include "common.h"

typedef struct {
    u8 pad0[0x150];
    s16 unk150;
    s16 unk152;
} Display;

extern Display D_00206AC0;
extern f32 func_004743C8(f32);
extern void func_0044A540(s32, s32, s32, s32, unsigned long);
extern void func_L01_0046E2D8(u8 *);

void func_L01_0046E3A8(u8 *arg0) {
    u8 *v1 = *(u8 **)(arg0 + 0xAC);
    u8 *v0 = *(u8 **)(v1 + 0x18);

    if (v0 == NULL || v0[0x20] == 0xFE || v0[0x20] == 0xFD || *(s32 *)(v1 + 0x1C) == 0) {
        s32 f = *(s32 *)(v1 + 0x4);
        if (f >= 0x58) {
            f32 x = (f32)(f - 0x57)
/ 12.0f;
            f32 t = func_004743C8(x);
            s32 c = t * 128.0f;
            c = (c << 24) | 0xFFFFFF;
            func_0044A540(0, D_00206AC0.unk152, 0, D_00206AC0.unk150, c);
        }
    }
    func_L01_0046E2D8(arg0);
}
