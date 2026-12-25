/* cflags: -G64 -fno-opt-stack @divpad */
/* C adapted from OpenRAC/rac3-decomp func_0018CCD8. */
#include "common.h"
#include "names/pal/core.h"

typedef struct {
    f32 angle;
    f32 previous;
    f32 frequency;
} SynthPhase;

extern f32 D_0016F920[][4];
extern f32 voice_noise_gain(f32, f32);
extern void *func_001480F8(void *, s32, s32);
extern void voice_interpolate_harmonics(s32, s32, f32, f32 *, f32 *, f32 *, f32 *, f32 *, f32, f32, f32);
extern void voice_advance_phase(SynthPhase *, f32 *, s32, f32);
extern void func_001503B8(s32, f32 *, f32 *, f32, f32);
extern void func_001504B0(s32, s32, s32, f32 *, f32 *, s32);
extern void func_00148348(f32 *, f32 *, f32 *, f32);
extern void func_001505B0(s32, f32 *);

/* Blends the previous and current spectrum at time, advances the phase and fills the harmonic
   phases and levels; returns their spacing and count. */
void func_0014FF60__pal(SynthPhase *state, s16 *output, f32 *work, f32 *prevLevel, f32 *prevPhase, f32 *phases, f32 *levels, s32 *voice, f32 period, f32 strength, f32 time, f32 *frequency, s32 *size) {
    f32 angle;
    f32 spacing = 512.0f / period;
    s32 n = (s32)(period * 0.5f);
    s32 factor;
    s32 count;
    s32 split;
    s32 start;
    f32 step;
    f32 gain;

    strength *= 256.0f;
    if ((s32)(spacing * n + 0.5f) >= 256) {
        n--;
    }
    if (n > 100) {
        n = 100;
    }
    if (strength < 256.0f) {
        factor = 100 / n;
    } else {
        factor = 1;
    }
    step = spacing / factor;
    count = n * factor;
    split = (s32)(strength * 0.001953125f * period);
    start = split * factor;
    gain = voice_noise_gain(period, step);
    func_001480F8(work, 0, 0x808);
    voice_interpolate_harmonics(n, split, gain, work, levels, prevLevel, phases, prevPhase, spacing, step, time);
    voice_advance_phase(state, &angle, 80, spacing);
    func_001503B8(n, phases, levels, angle, period);
    func_001504B0(count, n, factor, phases, levels, split);
    func_00148348(phases + start, phases + count, D_0016F920[*voice], 6.28318548f);
    func_001505B0(count, levels);
    *frequency = step;
    *size = count;
}
