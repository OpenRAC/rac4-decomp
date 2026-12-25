/* Not matching yet: BYTES 21/804 (7 words differ) (tools/try_func.py func_L00_005B7820 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x, y;
} Vec2;

extern vu0_q *D_00222250;
extern s32 *D_00222254;
extern Vec2 *D_00222258;
extern f32 D_004B1520[];
extern f32 D_004B1550[];
extern void func_0044D538(void *, s32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D938(void *, s32, s32, s32);
extern u32 func_00453C68(u32, u32, f32);
extern void func_L00_005B4DD8(const vu0_q *, f32, f32);
extern void func_L00_005B4E08(s32, u32, vu0_q *, s32 *, Vec2 *, f32, f32, f32);

/* The cosine and sine of an angle. */
static __inline__ void direction(f32 angle, f32 *x, f32 *y) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    *x = pair[0];
    *y = pair[1];
}

static __inline__ u32 faded_mask(s32 mode) {
    switch (mode) {
        case 0:
        case 1:
        case 5:
        case 9:
            return 0xFF000000;
    }
    return 0xFFFFFF;
}
static __inline__ u32 faded_mask2(s32 mode) {
    switch (mode) {
        case 0:
        case 1:
            return 0xFF000000;
        case 5:
        case 9:
            return 0xFF000000;
        default:
            return 0xFFFFFF;
    }
}
static __inline__ s32 least(s32 a, s32 b) { return a < b ? a : b; }
static __inline__ s32 least2(s32 a, s32 b) { return a > b ? b : a; }
/* Draws a tube around the z axis of a matrix: up to ten rings whose colour fades out ring by ring, the texture scrolled
 * by phase. */
void func_L00_005B7820(s32 *context, vu0_q *m, s32 texture, u32 color, f32 phase, s32 rings, s32 mode) {
    u32 faded;
    s32 count;
    s32 i;
    f32 fade;
    f32 mix;
    f32 angle;
    f32 step;

    func_0044D538(&D_00222250, texture);
    step = 0.31415927f;
    func_0044D2B8(&D_00222250, mode, 1, 1);
    switch (mode) {
        case 0:
        case 1:
        case 5:
        case 9:
            faded = color & 0xFF000000;
            break;
        default:
            faded = color & 0xFFFFFF;
            break;
    }
    phase = phase - (f32)(s32)phase + 7.0f;
    {
        vu0_q saved[1];
        vu0_q tip;

    saved[0] = vu0_turn4(vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0x3F800000)), m); tip = vu0_to_quad(saved[0]);
    if (rings > 10) {
        count = 10;
    } else {
        count = rings;
    }
    for (i = 0; i < 22; i++) {
        D_00222258[i].x = (f32)((i / 2) & 1);
        if ((i + count) & 1) {
            D_00222250[i] = tip;
            D_00222254[i] = color;
            D_00222258[i].y = phase;
        }
    }
    }
    if (rings < 0) {
        fade = 0.0f;
    } else {
        fade = 1.0f / (f32)rings;
    }
    mix = 0.0f;
    angle = 0.0f;
    func_L00_005B4DD8(m, D_004B1520[1], D_004B1550[1]);
    while (count != 0) {
        f32 x;
        f32 y;
        s32 side;
        u32 tint;

        angle += step;
        mix += fade;
        direction(angle, &x, &y);
        phase -= 1.0f;
        tint = func_00453C68(color, faded, mix);
        side = count & 1;
        func_L00_005B4E08(11, tint, D_00222250 + side, D_00222254 + side, D_00222258 + side, x,
                          phase, y);
        count--;
        func_0044D938(&D_00222250, 22, 1, 1);
    }
}
