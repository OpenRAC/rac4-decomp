/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"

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

extern s32 gui_element_set_visible(u32 handle, s32 enabled);
extern u32 color_mix(u32 from, u32 to, f32 blend);
extern f32 lerp_float(f32 a, f32 b, f32 t);
extern s32 func_005049B8(s32 handle, u32 value);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern s32 gui_element_set_size(u32 handle, f32 a, f32 b);

/* Decay the color and scale blend, then fade out once the timer falls below one. */
void func_004A3480(void)
{
    u32 color;
    f32 scale;
    f32 t;

    D_307B30.f8 -= 0.05f;
    if (D_307B30.f8 <= 0.0f) {
        D_307B30.f10 = 0.0f;
        gui_element_set_visible(0xE0001, 0);
        D_307B30.f24 &= ~1;
        return;
    }
    color = D_307B30.f4;
    scale = D_307B30.fC;
    if (0.0f < D_307B30.f10) {
        color = color_mix(color, D_307B30.f18, D_307B30.f10);
        scale *= lerp_float(1.0f, D_307B30.f14, D_307B30.f10);
        t = D_307B30.f10 - 0.1f;
        D_307B30.f10 = t > 0.0f ? t : 0.0f;
    }
    if (D_307B30.f8 < 1.0f) {
        color = ((u32)(s32)((f32)(color >> 24) * D_307B30.f8) << 24) | (color & 0xFFFFFF);
        scale *= lerp_float(2.0f, 1.0f, D_307B30.f8);
        func_005049B8(0xE0001, (s32)(D_307B30.f8 * 64.0f) << 24);
    }
    if (D_307B30.f8 < 1.0f || 0.0f < D_307B30.f10) {
        gui_element_set_color(0xE0001, color);
        gui_element_set_size(0xE0001, scale, scale);
    }
}
