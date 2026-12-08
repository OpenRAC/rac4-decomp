/* cflags: -ffast-math */
#include "common.h"

typedef struct Type1 {
    s32 f0;
    u32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    u32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} Type1;

/* Same object as D_307B30[] in src/pal/game/004A40E0.c (PAL 0x00307C30). */
extern Type1 D_307B30;

extern s32 func_00506000(s32 handle, s32 enabled);
extern u32 func_00454480(u32 from, u32 to, f32 blend);
extern f32 func_004756D0(f32 a, f32 b, f32 t);
extern s32 func_005049B8(s32 handle, u32 value);
extern s32 func_005063C0(s32 handle, u32 value);
extern s32 func_00506978(s32 handle, f32 a, f32 b);

// Lower D_307B30.f8 by 0.05; at or below zero clear f10, disable handle 0xE0001 and clear bit 0 of f24.
// Otherwise blend colour f4 and scale fC by f10 (which then decays by 0.1 down to zero); below f8 = 1 fade the
// alpha and scale by f8 and pass (f8 * 64) << 24 to func_005049B8. When either applied, set the colour and scale
// of handle 0xE0001.
void func_004A41E0(void)
{
    u32 color;
    f32 scale;
    f32 t;

    D_307B30.f8 -= 0.05f;
    if (D_307B30.f8 <= 0.0f) {
        D_307B30.f10 = 0.0f;
        func_00506000(0xE0001, 0);
        D_307B30.f24 &= ~1;
        return;
    }
    color = D_307B30.f4;
    scale = D_307B30.fC;
    if (0.0f < D_307B30.f10) {
        color = func_00454480(color, D_307B30.f18, D_307B30.f10);
        scale *= func_004756D0(1.0f, D_307B30.f14, D_307B30.f10);
        t = D_307B30.f10 - 0.1f;
        D_307B30.f10 = t > 0.0f ? t : 0.0f;
    }
    if (D_307B30.f8 < 1.0f) {
        color = ((s32)((f32)(color >> 24) * D_307B30.f8) << 24) | (color & 0xFFFFFF);
        scale *= func_004756D0(2.0f, 1.0f, D_307B30.f8);
        func_005049B8(0xE0001, (s32)(D_307B30.f8 * 64.0f) << 24);
    }
    if (D_307B30.f8 < 1.0f || 0.0f < D_307B30.f10) {
        func_005063C0(0xE0001, color);
        func_00506978(0xE0001, scale, scale);
    }
}
