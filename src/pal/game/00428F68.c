/* cflags: @divpad */
/* PAL version of func_00428D00: frame counts for 50 Hz. */
#include "common.h"

typedef struct {
    u8 pad0[0x150];
    s16 unk150;
    s16 unk152;
} Display;

extern Display D_00206AC0;
extern f32 func_00473AE0(f32);
extern f32 func_00473AE8(f32);
extern void func_00449E98(s32, s32, s32, s32, unsigned long);
extern void func_004292A0(u8 *);
extern void func_00428E80(u8 *);

void func_00428F68(u8 *arg0) {
    u8 *v1 = *(u8 **)(arg0 + 0xAC);

    if (*(s32 *)(v1 + 0x18) == 0) {
        if (arg0[0x20] == 2) {
            f32 t = func_00473AE0(1.0f - (f32)*(s32 *)(v1 + 0x4) / 50.0f);
            s32 c = t * 128.0f;
            c = (c << 24) | 0xFFFFFF;
            func_00449E98(0, D_00206AC0.unk152, 0, D_00206AC0.unk150, c);
            func_004292A0(arg0);
        } else {
            s32 f = *(s32 *)(v1 + 0x4);
            if (f >= 0x58) {
                f32 x = (f32)(f - 0x57) / 12.0f;
                f32 t = func_00473AE8(x);
                s32 c = t * 128.0f;
                c = (c << 24) | 0xFFFFFF;
                func_00449E98(0, D_00206AC0.unk152, 0, D_00206AC0.unk150, c);
            }
        }
    }
    func_00428E80(arg0);
}
