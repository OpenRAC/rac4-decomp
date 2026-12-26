/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
typedef struct Detector Detector;
typedef struct DampingState DampingState;
typedef struct {
    u32 unknown0;
    Detector *detector;
    DampingState *damping;
    f32 pitch, strength;
    s16 result, target;
    u16 mode, period;
    s16 active;
    u8 updateEnabled;
} State;
extern f32 voice_get_histogram_level(const DampingState *state);
extern f32 voice_energy_level(f32 value);
extern s32 voice_test_speech_threshold(Detector *state, f32 value);
extern void voice_confirm_speech(s16 mode, Detector *state, f32 threshold, f32 level);
extern void voice_track_noise(Detector *state, f32 value);
extern s32 voice_gate_release(s16 mode, u16 period, Detector *state, f32 threshold);
extern s32 voice_can_measure_gain(const Detector *state, s32 mode, f32 strength);
extern void voice_add_level(u8 index, DampingState *state);
extern s32 voice_compute_gain_correction(DampingState *state, s16 target);
extern void voice_age_histogram(DampingState *state);
/* Updates the voice activity detector for one frame from the energy and strength and, during
   speech, the gain histogram and correction. */
s32 voice_update_activity(State *state, f32 pitch, f32 strength)
{
    f32 level;
    f32 threshold;
    u8 index;
    s32 positive;
    state->pitch = pitch;
    state->strength = strength;
    level = voice_get_histogram_level(state->damping);
    positive = state->target >= 0;
    if (!state->mode)
        state->mode = 1;
    if (!state->period)
        state->period = 90;
    threshold = voice_energy_level(pitch);
    index = (u8)(s32)(threshold + 0.5f);
    voice_test_speech_threshold(state->detector, pitch);
    voice_confirm_speech((s16)state->mode, state->detector, threshold, level);
    voice_track_noise(state->detector, pitch);
    state->active = voice_gate_release((s16)state->mode, state->period, state->detector, threshold);
    if (voice_can_measure_gain(state->detector, positive, strength)) {
        voice_add_level(index, state->damping);
        if (state->updateEnabled)
            state->result = voice_compute_gain_correction(state->damping, state->target);
    } else {
        voice_age_histogram(state->damping);
    }
    return 0;
}
