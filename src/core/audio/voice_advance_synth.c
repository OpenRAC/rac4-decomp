/* cflags: @divpad -fno-opt-stack */
#include "common.h"
#include "names/core.h"

typedef struct {
    void *phase_state;
    s32 pad4[2];
    f32 *work;
    s32 pad10;
    f32 *previous_levels;
    f32 *previous_phases;
    f32 *phases;
    f32 *levels;
    s32 pad24[9];
    f32 time_stretch;
    f32 position;
    s32 pad50[3];
    s16 is_first_half;
    s16 pad5E;
    s32 pad60[2];
    s32 channel_index;
} SynthState;

extern void voice_make_harmonics(void *arg0, void *arg1, f32 *arg2, f32 *arg3, f32 *arg4,
                   f32 *arg5, f32 *arg6, s32 *arg7, f32 arg8, f32 arg9,
                   f32 arg10, f32 *arg11, s32 *arg12);

/* Synthesizes the next 80 samples of harmonics when due, choosing between two parameter pairs,
   and advances the position in the frame. */
void voice_advance_synth(SynthState *synth, f32 *frame, void *arg2, s32 *sample_count, f32 *arg4, s32 *arg5)
{
    f32 limit = synth->time_stretch * 160.0f;
    f32 fraction = synth->position;

    if (fraction <= limit) {
        f32 *p;

        fraction /= limit;
        p = frame + 2;
        if (fraction < 0.75f) {
            p = frame;
        }
        voice_make_harmonics(synth->phase_state, arg2, synth->work, synth->previous_levels, synth->previous_phases, synth->phases,
                      synth->levels, &synth->channel_index, p[0], p[1], fraction, arg4, arg5);
        *sample_count += 0x50;
        synth->position += 80.0f;
    }
    if (synth->is_first_half == 0 && synth->position > limit) {
        synth->position -= limit;
    }
}
