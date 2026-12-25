/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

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
extern f32 angle_wrap_pi(f32);

/* Sets up the eight waves from the given lengths, angle and spread, and sums their amplitudes and slopes. */
void func_L02_003C58D8(WaveSetup *setup) {
    s32 i;
    f32 longest = setup->longest;
    f32 shortest = setup->shortest;
    f32 height = 0.0f;
    f32 slopeY = height;
    f32 slopeX = height;
    s32 vf15;
    f32 middle = sqrt_asm(longest * shortest);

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
        Wave *wave = &D_0038CED0[i];
        f32 pair[2];
        f32 length = wave->length;
        f32 amplitude = wave->amplitude;
        f32 angle = wave->angle;
        f32 x, y, speed;

        vu0_sin_cos(angle_wrap_pi(angle), pair, vf15);
        x = pair[1] * 6.28318548f / length;
        y = pair[0] * 6.28318548f / length;
        speed = D_00223574 * 6.28318548f / length;
        D_0038CED0[i].x = x;
        D_0038CED0[i].y = y;
        D_0038CED0[i].speed = -sqrt_asm(speed);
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
    D_00223590 = sqrt_asm(slopeX * slopeX + slopeY * slopeY);
    D_00223594 = height;
}
