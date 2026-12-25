/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern vu0_q D_0022CCE0[];
extern s32 D_00222490;
extern s32 *D_00222494;
extern s32 D_002202F8;

extern s32 func_001633D0(void);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern f32 math_cos(f32);
extern f32 angle_add(f32, f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern void strip_draw_animated(s32, vu0_q, vu0_q, f32, f32);

static __inline__ vu0_q wave_at(f32 phase, f32 size) {
    f32 wave = size * math_cos(phase + phase) * 0.25f;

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
void wave_band_draw(vu0_q from, vu0_q to, s32 texture, s32 count, f32 *scrolls, f32 *phases, f32 *speeds, s32 color, f32 size) {
    s32 i;
    s32 last;

    gs_set_blend_mode(&D_00222490, 1, 1, 1);
    gs_set_texture(&D_00222490, texture);
    D_002202F8 |= 1;
    for (i = 0; i < (last = count - 1); i++) {
        vu0_q start = vector_lerp(from, to, (f32)i / (f32)last);
        vu0_q end = vector_lerp(from, to, (f32)(i + 1) / (f32)last);
        vu0_q side = wave_at(phases[i], size);
        vu0_q other = wave_at(phases[i + 1], size);

        D_00222494[0] = color;
        D_00222494[1] = color;
        D_00222494[2] = color;
        D_00222494[3] = color;
        strip_draw_animated(4, vu0_add_xyz(side, start), vu0_add_xyz(other, end), scrolls[i], size);
        advance(&scrolls[i], 1.0f);
        phases[i] = angle_add(phases[i], speeds[i]);
    }
}
