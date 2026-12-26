/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct PitchControls {
    u8 pad0[0x18];
    f32 pitch_factor;
    s32 pitch_offset_hz;
    s16 shift_offset;
    u8 pad22[2];
    f32 shift_scale;
    s16 shift_start;
    u8 pad2A[6];
    f32 pitch_multiplier;
    f32 strength_gain;
} PitchControls;

typedef struct EncoderState {
    void *sample_ring;
    s32 *f4;
    s32 f8;
    u8 padC[4];
    s32 *pitch_tracker;
    void *pitch_history;
    s32 *f18;
    s32 f1C;
    s32 f20;
    u8 pad24[4];
    s32 enabled;
    u8 pad2C[4];
    s32 previous_strength;
    f32 previous_period;
    s32 previous_coded_strength;
    f32 previous_coded_period;
    s32 f40;
    s32 pitch_controls_enabled;
    PitchControls *pitch_controls;
    s32 f4C;
    u8 pad50[8];
} EncoderState;

extern s32 *(*voice_alloc[])(s32, s32);

s32 voice_create_sample_ring(s32 arg0, void **arg1);
s32 func_0014B890(s32 **arg0, f32 arg1);
s32 voice_create_pitch_tracker(s32 **arg0);
s32 voice_create_pitch_history(void **arg0);
s32 voice_create_attack_tracker(s32 **arg0);

/* Allocates the encoder analysis state and its sub-objects and sets the defaults; returns 1 on
   failure. */
s32 voice_create_analysis(EncoderState **out, s32 context) {
    EncoderState *state;
    PitchControls *post;

    if (out == NULL) {
        return 1;
    }
    *out = NULL;
    state = (EncoderState *)voice_alloc[0](1, 0x58);
    if (state == NULL) {
        return 1;
    }
    *out = state;
    state->f40 = context;
    state->pitch_controls_enabled = 1;
    post = (PitchControls *)voice_alloc[0](1, 0x38);
    state->pitch_controls = post;
    if (post == NULL) {
        return 1;
    }
    post->pitch_factor = 1.0f;
    post->pitch_offset_hz = 0;
    post->shift_offset = 0;
    post->shift_scale = 1.0f;
    post->shift_start = 0;
    post->pitch_multiplier = 1.0f;
    post->strength_gain = 1.0f;
    if (voice_create_sample_ring(0x173, &state->sample_ring) != 0) {
        return 1;
    }
    if (func_0014B890(&state->f4, 0.99f) != 0) {
        return 1;
    }
    state->f8 = 0;
    if (voice_create_pitch_tracker(&state->pitch_tracker) != 0) {
        return 1;
    }
    if (voice_create_pitch_history(&state->pitch_history) != 0) {
        return 1;
    }
    if (voice_create_attack_tracker(&state->f18) != 0) {
        return 1;
    }
    state->f20 = 1;
    state->f1C = 0;
    state->enabled = 1;
    state->previous_strength = 0;
    state->previous_period = 100.0f;
    state->previous_coded_strength = 0;
    state->previous_coded_period = 100.0f;
    state->f4C = 0;
    return 0;
}
