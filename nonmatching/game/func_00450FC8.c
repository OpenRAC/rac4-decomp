/* Not matching yet: BYTES 352/616 (123 words differ) (tools/try_func.py func_00450FC8 --diff). Not part of the build. */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 u;
    f32 v;
} TexCoord;

extern u8 D_00222250;
extern TexCoord *D_00222258;

extern void func_0044D538(void *, s32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D938(void *, s32, s32, s32);
extern void func_00450EB0(s32, f32, f32, void *, s32, f32 *, s32);
extern f32 func_00453940(f32);

/* Draws a rounded bar as a run of textured strips: the half height follows a sine over the
   slices, and the two columns of the texture alternate between them. */
void func_00450FC8(u8 *unused, f32 width, f32 low, f32 high, f32 phase, s32 count, void *matrix,
                   s32 texture, s32 pad, s32 colors, s32 mode) {
    s32 i;
    s32 n;
    s32 k;
    f32 x;
    f32 step;
    f32 half;
    f32 dx;
    f32 t;

    n = count > 0 ? count : 1;
    func_0044D538(&D_00222250, texture);
    func_0044D2B8(&D_00222250, mode, 1, 1);
    for (i = 0; i < 0x16; i++) {
        D_00222258[i].u = (i / 2) & 1;
    }
    x = width;
    step = (high - low) * 2.0f / (f32)(n & ~1);
    dx = (width + width) / (f32)n;
    half = (f32)n * 0.5f;
    k = 1;
    func_00450EB0(0, n >= 2 ? low : high, x, matrix, 0x16, &phase, colors);
    for (; k <= n; k++) {
        f32 radius;

        t = fabs_asm(half - (f32)k);
        if (t <= 0.5f) {
            if (n & 1) {
                radius = high;
                x -= dx;
            } else {
                x = 0.0f;
            }
        } else {
            t = half - t;
            if (t == 0.0f) {
                radius = low;
            } else {
                radius = func_00453940((step * t + low) * 1.5707964f / high) * high;
            }
            x -= dx;
        }
        func_00450EB0(k & 1, radius, x, matrix, 0x16, &phase, colors);
        func_0044D938(&D_00222250, 0x16, 1, 1);
    }
}
