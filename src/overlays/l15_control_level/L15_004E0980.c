/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

extern vu0_q D_0022CCE0[];
extern s32 D_00222490;
extern s32 *D_00222494;
extern s32 D_002202F8;

extern s32 func_001633D0(void);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern f32 func_00453928(f32);
extern f32 func_00453B10(f32, f32);
extern vu0_q func_004756E0(vu0_q, vu0_q, f32);
extern void func_L15_004DDEB8(s32, vu0_q, vu0_q, f32, f32);

static __inline__ vu0_q wave_at(f32 phase, f32 size) {
    f32 wave = size * func_00453928(phase + phase) * 0.25f;

    return vu0_scale_xyz(D_0022CCE0[2], vu0_float_x(wave));
}

static __inline__ void advance(f32 *value, f32 limit) {
    f32 step = (f32)(func_001633D0() % 0x8000) * (1.0f / 32768.0f) * 0.005f + 0.005f;

    *value += step;
    if (*value > limit) {
        *value -= limit;
    }
}

/* Draws a wavy band between two points, each point of it with a phase and a speed of its own, and moves its texture on. */
void func_L15_004E0980(vu0_q from, vu0_q to, s32 texture, s32 count, f32 *coords, f32 *phases, f32 *speeds, s32 color, f32 size) {
    s32 i;
    s32 last;

    func_0044D2B8(&D_00222490, 1, 1, 1);
    func_0044D538(&D_00222490, texture);
    D_002202F8 |= 1;
    for (i = 0; i < (last = count - 1); i++) {
        vu0_q start = func_004756E0(from, to, (f32)i / (f32)last);
        vu0_q end = func_004756E0(from, to, (f32)(i + 1) / (f32)last);
        vu0_q side = wave_at(phases[i], size);
        vu0_q other = wave_at(phases[i + 1], size);

        D_00222494[0] = color;
        D_00222494[1] = color;
        D_00222494[2] = color;
        D_00222494[3] = color;
        func_L15_004DDEB8(4, vu0_add_xyz(side, start), vu0_add_xyz(other, end), coords[i], size);
        advance(&coords[i], 1.0f);
        phases[i] = func_00453B10(phases[i], speeds[i]);
    }
}
