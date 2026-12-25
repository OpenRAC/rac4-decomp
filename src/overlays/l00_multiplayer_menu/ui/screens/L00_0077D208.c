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

/* Draws a string at screen coordinates given in pixels of a 512 by 416 screen, shifting it by
   half its width for alignment 0 or 2. The color bytes are swapped from RGB to BGR order. */
void func_L00_0077D208(Font *font, f32 x, f32 y, s32 unused, u32 color, void *text, s32 length, s32 arg7, s32 align, s32 clip)
{
    f32 width;
    f32 s;

    if (func_L00_0077D1C0(clip) != 0) {
        return;
    }
    x *= 0.001953125f;
    y *= 0.0024038462f;
    if (align == 0 || align == 2) {
        if (text != NULL && length != 0) {
            width = (f32)func_L00_005C0880(text, length, D_002203DC) / D_002203FC;
        } else {
            width = 0.0f;
        }
        width *= 0.5f;
        if (align != 0) {
            x -= width;
        } else {
            x += width;
        }
    }
    s = font->x4;
    y *= s;
    x *= s;
    func_00454A70((f32)(s32)(x * D_002203FC), (f32)(s32)((y - D_00220418 * 0.8f) * D_00220400),
                  D_002203DC * 0.8f,
                  ((color >> 24) << 24) | ((color & 0xFF) << 16) | (color & 0xFF00) | ((color >> 16) & 0xFF),
                  (s32)text, length, D_002203E0 * 0.8f, 1, 0, 0, 0.0f, 0.0f);
}
