/* cflags: @divpad */
#include "common.h"

extern s32 D_00222B28;
extern u8 D_003AB1A0[];
extern void func_00451938(void *, u8 *, s32, u8 *, f32);

void func_L01_004C8158(u8 *arg0) {
    u8 *s0 = D_003AB1A0;
    u8 *s1 = *(u8 **)(arg0 + 0xAC);
    f32 f20 = (f32)*(s32 *)(s1 + 0x8A8) / 15.0f;

    func_00451938(&D_00222B28, s1 + 0x5A0, 2, s0, f20);
    func_00451938(&D_00222B28, s1 + 0x620, 2, s0, f20);
    func_00451938(&D_00222B28, s1 + 0x6A0, 2, s0, f20);
    func_00451938(&D_00222B28, s1 + 0x720, 2, s0, f20);
    func_00451938(&D_00222B28, s1 + 0x7A0, 2, s0, f20);
    func_00451938(&D_00222B28, s1 + 0x820, 2, s0, f20);
}
