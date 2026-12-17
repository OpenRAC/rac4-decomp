#include "common.h"

extern f32 D_002203DC;
extern f32 D_002203E0;
extern f32 D_002203FC;
extern f32 D_00220400;
extern f32 D_00220418;

extern s32 func_L00_0077D1C0(s32);
extern s32 func_L00_005C0880(void *, s32, f32);
extern void func_00454A70(
    f32, f32, f32, unsigned long, s32, s32,
    f32, s32, s32, unsigned long, f32, f32
);

typedef struct {
    f32 x0;
    f32 x4;
} Font;

void func_L00_0077D208(Font *font, f32 x, f32 y, s32 arg3, u32 color, void *str, s32 len, s32 arg7, s32 align, s32 arg9)
{
    f32 w;
    f32 s;

    if (func_L00_0077D1C0(arg9) != 0) {
        return;
    }
    x *= 0.001953125f;
    y *= 0.0024038462f;
    if (align == 0 || align == 2) {
        if (str != NULL && len != 0) {
            w = (f32)func_L00_005C0880(str, len, D_002203DC) / D_002203FC;
        } else {
            w = 0.0f;
        }
        w *= 0.5f;
        if (align != 0) {
            x -= w;
        } else {
            x += w;
        }
    }
    s = font->x4;
    y *= s;
    x *= s;
    func_00454A70((f32)(s32)(x * D_002203FC), (f32)(s32)((y - D_00220418 * 0.8f) * D_00220400),
                  D_002203DC * 0.8f,
                  ((color >> 24) << 24) | ((color & 0xFF) << 16) | (color & 0xFF00) | ((color >> 16) & 0xFF),
                  (s32)str, len, D_002203E0 * 0.8f, 1, 0, 0, 0.0f, 0.0f);
}
