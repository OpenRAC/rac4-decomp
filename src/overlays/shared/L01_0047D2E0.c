/* cflags: @divpad */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 D_00222B10;
extern s32 D_00222B18;
extern u8 D_003AC8C0[];
extern void func_0044D538(s32 *, s32);
extern void func_0044D2B8(s32 *, s32, s32, s32);
extern void func_0044D938(s32 *, s32, s32, s32);
extern void func_00453718(s32, void *, s32);
extern s32 func_00547D58(void *, s32);
extern u32 func_0047ED10(s32);
extern u32 func_00453C68(u32, u32, f32);
extern void func_L01_0047C448(u128, u32, f32, f32);

static inline u32 address(u32 base, u32 offset) {
    return base + offset;
}

void func_L01_0047D2E0(u8 *self) {
    u8 *vars = *(u8 **)(self + 0xAC);
    s32 t = *(s16 *)(vars + 0x20);
    f32 ft = t;
    s32 left = 30 - t;
    f32 fade = 1.0f - ft / 30.0f;
    f32 scale;
    f32 s;
    s32 color;

    func_0044D538(&D_00222B10, 0x16);
    func_00453718(D_00222B18, (void *)address((u32)D_003AC8C0, 0x60), 0x20);
    color = 0xBF000F5F;
    if (func_00547D58(*(void **)(*(u8 **)(vars + 0x34) + 0x26E4), 10) >= 9) {
        color = 0xBF5F0F00;
    }
    if (func_00547D58(*(void **)(*(u8 **)(vars + 0x34) + 0x26E4), 10) >= 0x62) {
        color = func_0047ED10(0xBF);
    }
    if (self[0x20] == 3) {
        s = 1.0f - left / 10.0f;
        scale = s >= 0.0f ? s * 10.0f : 0.0f;
    } else if (self[0x20] == 4) {
        color = func_00453C68(color, color & 0xFFFFFF, fade);
    }
    func_L01_0047C448(*(u128 *)(self + 0x10), color, 1.0f, scale);
    func_0044D2B8(&D_00222B10, 1, 1, 1);
    func_0044D938(&D_00222B10, 6, 1, 1);
    color = 0xFF00FFFF;
    if (func_00547D58(*(void **)(*(u8 **)(vars + 0x34) + 0x26E4), 10) >= 9) {
        color = -0x100;
    }
    if (func_00547D58(*(void **)(*(u8 **)(vars + 0x34) + 0x26E4), 10) >= 0x62) {
        color = func_0047ED10(0x7F);
    }
    if (self[0x20] == 3) {
        s = 1.0f - left / 5.0f;
        scale = s >= 0.0f ? s * 10.0f : 0.0f;
    } else if (self[0x20] == 4) {
        color = func_00453C68(color, color & 0xFFFFFF, fade);
    }
    func_L01_0047C448(*(u128 *)(self + 0x10), color, 0.3f, scale);
    func_0044D538(&D_00222B10, 0x16);
    func_0044D2B8(&D_00222B10, 2, 1, 1);
    func_0044D938(&D_00222B10, 6, 1, 1);
}
