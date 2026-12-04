/* cflags: -mno-split-addresses */
#include "common.h"

f32 D_00221A10 = 0.0f;
f32 D_00221A18 = 0.0f;
extern f32 D_L01_00221A14[];
extern f32 D_00221A1C[];

extern f32 func_00472EB8(f32, f32);

void func_L01_00473F98(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 i;
    for (i = 0; i < 4; i++) {
        f32 *a = (f32 *)(vars + 0x40);
        f32 *b = (f32 *)(vars + 0x50);
        f32 *c = (f32 *)(vars + 0x60);
        b[i] += c[i];
        if (b[i] >= 1.0f) {
            b[i] = 0.0f;
            c[i] = func_00472EB8(D_00221A10, D_L01_00221A14[0]) * 0.0200000014f;
            a[i] = func_00472EB8(D_00221A18, D_00221A1C[0]);
        }
    }
}
