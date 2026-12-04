/* cflags: @divpad */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 D_00222C10;
extern s32 D_00222C18;
extern u8 D_003AC8C0[];
extern void func_0044DBE0(s32 *, s32);
extern void func_0044D960(s32 *, s32, s32, s32);
extern void func_0044DFE0(s32 *, s32, s32, s32);
extern void func_00453F30(s32, void *, s32);
extern s32 func_005492C0(void *, s32);
extern u32 func_0047F640(s32);
extern u32 func_00454480(u32, u32, f32);
extern void func_L01_0047D9B0(u128, u32, f32, f32);

static inline u32 address(u32 base, u32 offset) {
    return base + offset;
}

void func_L01_0047E848(u8 *self) {
    u8 *vars = *(u8 **)(self + 0xAC);
    s32 t = *(s16 *)(vars + 0x20);
    f32 ft = t;
    s32 left = 25 - t;
    f32 fade = 1.0f - ft / 25.0f;
    f32 scale;
    f32 s;
    s32 color;

    func_0044DBE0(&D_00222C10, 0x16);
    func_00453F30(D_00222C18, (void *)address((u32)D_003AC8C0, 0x60), 0x20);
    color = 0xBF000F5F;
    if (func_005492C0(*(void **)(*(u8 **)(vars + 0x34) + 0x26E4), 10) >= 9) {
        color = 0xBF5F0F00;
    }
    if (func_005492C0(*(void **)(*(u8 **)(vars + 0x34) + 0x26E4), 10) >= 0x62) {
        color = func_0047F640(0xBF);
    }
    if (self[0x20] == 3) {
        s = 1.0f - left * 0.125f;
        scale = s >= 0.0f ? s * 10.0f : 0.0f;
    } else if (self[0x20] == 4) {
        color = func_00454480(color, color & 0xFFFFFF, fade);
    }
    func_L01_0047D9B0(*(u128 *)(self + 0x10), color, 1.0f, scale);
    func_0044D960(&D_00222C10, 1, 1, 1);
    func_0044DFE0(&D_00222C10, 6, 1, 1);
    color = 0xFF00FFFF;
    if (func_005492C0(*(void **)(*(u8 **)(vars + 0x34) + 0x26E4), 10) >= 9) {
        color = -0x100;
    }
    if (func_005492C0(*(void **)(*(u8 **)(vars + 0x34) + 0x26E4), 10) >= 0x62) {
        color = func_0047F640(0x7F);
    }
    if (self[0x20] == 3) {
        s = 1.0f - left * 0.25f;
        scale = s >= 0.0f ? s * 10.0f : 0.0f;
    } else if (self[0x20] == 4) {
        color = func_00454480(color, color & 0xFFFFFF, fade);
    }
    func_L01_0047D9B0(*(u128 *)(self + 0x10), color, 0.3f, scale);
    func_0044DBE0(&D_00222C10, 0x16);
    func_0044D960(&D_00222C10, 2, 1, 1);
    func_0044DFE0(&D_00222C10, 6, 1, 1);
}
