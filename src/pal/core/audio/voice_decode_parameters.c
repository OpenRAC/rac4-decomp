/* cflags: -fno-opt-stack @divpad */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct SynthState {
    u8 unk0[0x2C];
    f32 pitch_factor;
    f32 pitch_offset_hz;
    u8 unk34[8];
    f32 pitch_multiplier;
    f32 strength_gain;
    u8 unk44[0x28];
    f32 previous_period;
    f32 previous_strength;
} SynthState;

typedef struct FrameCodes {
    s32 gain_code;
    s32 strength_code;
    s32 period_code;
    s32 spectrum_codes[1];
} FrameCodes;

typedef struct PitchStrength {
    f32 period;
    f32 strength;
} PitchStrength;

typedef struct DecodedFrame {
    f32 mid_period;
    f32 mid_strength;
    PitchStrength current;
    f32 gain;
    s32 reflection_angles[1];
} DecodedFrame;

extern f32 voice_decode_strength_levels[];
extern f32 voice_decode_gain_levels[];
extern f32 voice_fast_exp(f32 x);
extern void voice_decode_reflection_angles(f32 x, s32 *src, s32 *dst, s32 n, void *arg);

/* Decodes the 17 parameter codes into a frame: period, strength, level and spectrum
   coefficients, using and updating the previous state. */
void func_00150E80__pal(SynthState *synth, FrameCodes *codes, void *work, DecodedFrame *frame) {
    f32 lo;
    f32 hi;
    f32 cur;
    f32 rate;
    f32 res;
    f32 t;
    s32 bit;
    s32 idx;
    s32 sel;
    PitchStrength *s;

    s = &frame->current;
    lo = synth->previous_period;
    hi = synth->previous_strength;
    bit = codes->strength_code & 8;
    idx = codes->strength_code - bit;
    if (idx >= 8) {
        idx = 0;
    }
    s->strength = voice_decode_strength_levels[idx];
    if (bit == 0) {
        frame->mid_strength = hi;
    } else {
        frame->mid_strength = s->strength;
    }
    s->period = voice_fast_exp(5.075174f - (f32)codes->period_code * 0.01174797f);
    t = 8000.0f / s->period;
    t = t * synth->pitch_factor * synth->pitch_multiplier + synth->pitch_offset_hz;
    s->period = 8000.0f / t;
    if (s->period < 8.0f) {
        s->period = 8.0f;
    }
    if (s->period > 160.0f) {
        s->period = 160.0f;
    }
    cur = s->period;
    rate = s->strength;
    if (cur <= lo * 1.25f && lo * 0.8f <= cur) {
        res = (lo + cur) * 0.5f;
    } else {
        if (rate < hi) {
            res = lo;
            rate = hi;
        } else {
            res = cur;
        }
        if (res < 30.0f && rate * res * 0.5f < 1.0f) {
            res = lo < cur ? cur : lo;
        }
    }
    frame->mid_period = res;
    sel = codes->gain_code;
    if (sel >= 64) {
        sel = 0;
    }
    frame->gain = voice_decode_gain_levels[sel];
    voice_decode_reflection_angles(s->strength, codes->spectrum_codes, frame->reflection_angles, 12, work);
    s->strength = s->strength * synth->strength_gain;
}
