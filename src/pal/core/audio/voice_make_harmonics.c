/* cflags: -G64 -fno-opt-stack @divpad */
/* C adapted from OpenRAC/rac3-decomp func_0018CCD8. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    f32 angle;
    f32 previous;
    f32 frequency;
} SynthPhase;

extern f32 voice_phase_random_seeds[][4];
extern f32 voice_noise_gain(f32, f32);
extern void *voice_clear_memory(void *, s32, s32);
extern void voice_interpolate_harmonics(s32, s32, f32, f32 *, f32 *, f32 *, f32 *, f32 *, f32, f32, f32);
extern void voice_advance_phase(SynthPhase *, f32 *, s32, f32);
extern void voice_prepare_harmonic_phases(s32, f32 *, f32 *, f32, f32);
extern void voice_expand_harmonics(s32, s32, s32, f32 *, f32 *, s32);
extern void voice_fill_random(f32 *, f32 *, f32 *, f32);
extern void voice_limit_amplitude_sum(s32, f32 *);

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
    voice_clear_memory(work, 0, 0x808);
    voice_interpolate_harmonics(n, split, gain, work, levels, prevLevel, phases, prevPhase, spacing, step, time);
    voice_advance_phase(state, &angle, 80, spacing);
    voice_prepare_harmonic_phases(n, phases, levels, angle, period);
    voice_expand_harmonics(count, n, factor, phases, levels, split);
    voice_fill_random(phases + start, phases + count, voice_phase_random_seeds[*voice], 6.28318548f);
    voice_limit_amplitude_sum(count, levels);
    *frequency = step;
    *size = count;
}
