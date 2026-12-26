/* cflags: -G64 -fno-opt-stack */
/* C adapted from OpenRAC/rac3-decomp func_00188068. */
#include "common.h"
#include "names/core.h"

typedef struct {
    s32 capacity;
    s32 cursor;
    f32 *data;
} SampleRing;

typedef struct {
    f32 first;
    f32 second;
    f32 factor;
} FilterMemory;

typedef struct {
    f32 period;
    s32 index;
} PeriodState;

typedef struct {
    f32 period;
    s32 index;
    f32 *history;
} PitchHistory;

typedef struct {
    f32 power[4];
    f32 product[4];
    f32 totalPower;
    f32 totalProduct;
    s32 phase;
    s32 offset;
} PhaseState;

typedef struct {
    u8 pad[24];
    f32 scale;
    f32 bias;
    s16 first;
    f32 factor;
    s16 second;
    f32 gain;
    f32 strength;
    f32 period;
} VoicePostFilter;

typedef struct {
    f32 noise;
    f32 threshold;
    f32 framesPerMs;
    s16 pad;
    s16 attack;
    s16 release;
    s8 startup;
    s8 above;
    s8 speech;
    s8 active;
} VoiceGate;

typedef struct {
    f32 *bins;
    f32 mean;
    s16 age;
} VoiceHistogram;

typedef struct {
    void *owner;
    VoiceGate *gate;
    VoiceHistogram *histogram;
    f32 energy;
    f32 confidence;
    s16 gain;
    s16 target;
    u16 sensitivity;
    u16 hold;
    s16 active;
    u8 adjust;
} VoiceActivity;

typedef struct {
    SampleRing *ring;
    FilterMemory *filter;
    f32 confidence;
    s32 pad;
    PeriodState *periodState;
    PitchHistory *history;
    PhaseState *phaseState;
    f32 level;
    s32 enabled;
    s32 lastMode;
    s32 mode;
    f32 energy;
    f32 strength;
    f32 period;
    f32 previousStrength;
    f32 previousPeriod;
    void *context;
    s32 postProcess;
    VoicePostFilter *post;
    VoiceActivity *activity;
    u8 tail[8];
} VoiceEncoder;

extern f32 voice_blend_period(f32, f32, f32, f32);
extern void voice_read_analysis_window(SampleRing *, f32 *, s32 *, s32, f32);
extern f32 voice_measure_correlation_peak(f32 *, s32, f32 *, f32, f32);
extern f32 voice_interpolate_strength(f32, f32, f32, f32 *, f32);

/* Estimates the intermediate period and strength of a frame from the encoder state, doubling the
   period when asked. mode is unused. */
void voice_interpolate_frame(VoiceEncoder *state, f32 *frame, s32 center, s16 mode, f32 level, s32 doubled) {

    f32 samples[264];
    s32 length;
    f32 score;
    f32 *current = frame + 2;
    f32 period = voice_blend_period(state->period, current[0], state->strength, current[1]);

    if (doubled == 1) {
        period += period;
    }
    voice_read_analysis_window(state->ring, samples, &length, center, period);
    frame[0] = voice_measure_correlation_peak(samples, length, &score, period, 0.1f);
    if (doubled == 1) {
        frame[0] *= 0.5f;
    }
    frame[1] = voice_interpolate_strength(state->strength, current[1], level, &state->level, score);
}
