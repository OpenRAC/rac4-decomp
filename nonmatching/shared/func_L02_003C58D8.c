/* Not matching yet: SIZE ours 720 / disc 728 (tools/try_func.py func_L02_003C58D8 --diff). Not part of the build. */
/* cflags: @divpad -O2 -G8 -fopt-stack -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 amplitude;
    f32 angle;
    f32 length;
    f32 phase;
    f32 x;
    f32 y;
    f32 speed;
} Wave;

typedef struct {
    u8 pad0[8];
    f32 step;
    f32 amplitude;
    f32 longest;
    f32 shortest;
    f32 angle;
    f32 spread;
    f32 mix;
} WaveSetup;

extern Wave D_0038CED0[];
extern s32 D_0039B4A0[];
extern f32 D_00223574;
extern f32 D_00223590;
extern f32 D_00223594;
extern f32 func_L02_003C57C8(f32);

/* Stores the cosine and the sine of an angle, in this order. The resident VU0 program takes and returns them in $vf15. */
static __inline__ void cos_sin(f32 *result, f32 angle) {
    vu0_q pair;

    __asm__("qmtc2.ni %1, $vf15" : "=r"(pair) : "r"(angle));
    __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(pair) : "0"(pair) : "vf15");

    result[0] = vec_x(pair);
    result[1] = vec_y(pair);
}

/* Sets up the eight waves from the given lengths, angle and spread, and sums their amplitudes and slopes. */
void func_L02_003C58D8(WaveSetup *setup) {
    s32 i;
    f32 longest = setup->longest;
    f32 shortest = setup->shortest;
    f32 height = 0.0f;
    f32 slopeY = height;
    f32 slopeX = height;
    f32 middle = __builtin_sqrtf(longest * shortest);

    for (i = 0; i < 8; i++) {
        f32 spread = setup->spread * 45.0f;
        D_0038CED0[i].angle = (setup->angle + spread * ((f32)D_0039B4A0[i] - 3.5f)) * 0.0174532924f;
        if (i < 4) {
            D_0038CED0[i].length = shortest + (middle - shortest) * setup->mix * (f32)i * 0.291666657f;
        } else {
            D_0038CED0[i].length = longest + (middle - longest) * setup->mix * (f32)(7 - i) * 0.291666657f;
        }
        D_0038CED0[i].amplitude = D_0038CED0[i].length * setup->amplitude;
        D_0038CED0[i].phase = (f32)i * 0.785398185f;
    }
    D_00223574 = setup->step * 6.28318548f * setup->step * 2.0f / (shortest + D_0038CED0[3].length);
    for (i = 0; i < 8; i++) {
        f32 pair[2];
        f32 length = D_0038CED0[i].length;
        f32 amplitude = D_0038CED0[i].amplitude;
        f32 angle = D_0038CED0[i].angle;
        f32 x, y, speed;

        cos_sin(pair, func_L02_003C57C8(angle));
        x = pair[1] * 6.28318548f / length;
        y = pair[0] * 6.28318548f / length;
        speed = D_00223574 * 6.28318548f / length;
        D_0038CED0[i].x = x;
        D_0038CED0[i].y = y;
        D_0038CED0[i].speed = -__builtin_sqrtf(speed);
        if (0.0f <= x) {
            slopeX += amplitude * x;
        } else {
            slopeX -= amplitude * x;
        }
        if (0.0f <= y) {
            slopeY += amplitude * y;
        } else {
            slopeY -= amplitude * y;
        }
        height += amplitude;
    }
    D_00223590 = __builtin_sqrtf(slopeX * slopeX + slopeY * slopeY);
    D_00223594 = height;
}
