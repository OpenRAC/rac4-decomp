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

extern Type1 D_307B30;

extern s32 func_00504F68(u32 handle, s32 enabled);
extern u32 func_00453C68(u32 from, u32 to, f32 blend);
extern f32 func_004756D0(f32 a, f32 b, f32 t);
extern s32 func_005049B8(s32 handle, u32 value);
extern s32 func_00505328(s32 handle, u32 value);
extern s32 func_005058E0(u32 handle, f32 a, f32 b);

/* Decay the color and scale blend, then fade out once the timer falls below one. */
void func_004A3480(void)
{
    u32 color;
    f32 scale;
    f32 t;

    D_307B30.f8 -= 0.05f;
    if (D_307B30.f8 <= 0.0f) {
        D_307B30.f10 = 0.0f;
        func_00504F68(0xE0001, 0);
        D_307B30.f24 &= ~1;
        return;
    }
    color = D_307B30.f4;
    scale = D_307B30.fC;
    if (0.0f < D_307B30.f10) {
        color = func_00453C68(color, D_307B30.f18, D_307B30.f10);
        scale *= func_004756D0(1.0f, D_307B30.f14, D_307B30.f10);
        t = D_307B30.f10 - 0.1f;
        D_307B30.f10 = t > 0.0f ? t : 0.0f;
    }
    if (D_307B30.f8 < 1.0f) {
        color = ((u32)(s32)((f32)(color >> 24) * D_307B30.f8) << 24) | (color & 0xFFFFFF);
        scale *= func_004756D0(2.0f, 1.0f, D_307B30.f8);
        func_005049B8(0xE0001, (s32)(D_307B30.f8 * 64.0f) << 24);
    }
    if (D_307B30.f8 < 1.0f || 0.0f < D_307B30.f10) {
        func_00505328(0xE0001, color);
        func_005058E0(0xE0001, scale, scale);
    }
}
