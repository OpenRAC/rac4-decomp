#include "common.h"

extern s32 D_002222C4;
extern s32 D_002224E8[2];
extern s32 D_002224F0[2];

extern f32 func_00453928(f32);
extern u32 func_00453C68(u32, u32, f32);

/* Port of the existing project PAL pulse routine; U.S. uses frames unchanged. */
u32 func_L00_005E6358(u32 a, u32 b, s32 frames, s32 idx, s32 reset, s32 mode) {
    s32 *last = &D_002224F0[idx];
    s32 *count = &D_002224E8[idx];
    s32 n;
    s32 m;
    f32 t;

    if (*last != D_002222C4) {
        *last = D_002222C4;
        (*count)++;
    }
    if (reset) {
        *count = 0;
    }
    n = frames;
    switch (mode) {
    case 0:
        m = *count % (n * 2);
        if (m >= n) {
            t = 1.0f - (f32)(m - n) / (f32)n;
        } else {
            t = (f32)m / (f32)n;
        }
        break;
    case 1:
        t = func_00453928((f32)(*count % n) / (f32)n * 3.1415925f);
        t = t * t;
        t = t * t;
        break;
    default:
        t = 0.5f;
        break;
    }
    return func_00453C68(b, a, t);
}
