/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct PairCodebook {
    s32 unk0;
    Vec2f *coarse_points;
    Vec2f *f8;
    s32 unkC;
    Vec2f *f10;
    Vec2f *f14;
    s32 f18;
    s32 *f1C;
} PairCodebook;

typedef struct DecodeWork {
    u8 pad0[0x140];
    f32 decoded_values[12];
    f32 predicted_pair[2];
} DecodeWork;

extern PairCodebook voice_decode_reflection_strong_codebook;
extern PairCodebook voice_decode_reflection_weak_codebook;
extern PairCodebook voice_decode_reflection_second_codebook;
extern PairCodebook voice_decode_reflection_third_codebook;
extern PairCodebook voice_decode_reflection_fourth_codebook;
extern f32 voice_decode_reflection_strong_bias[];
extern f32 voice_decode_reflection_weak_bias[];
extern f32 *D_0016F8E8[];
extern f32 *D_0016F900[];
extern PairCodebook *voice_decode_late_codebooks[];

void voice_add_rotated_pairs(PairCodebook **tabs, s32 n, s32 *idx, Vec2f *out);

/* Decodes six stages of index pairs into 12 values, each stage adding a 2x(n) matrix product of the
 * values decoded so far, then writes the values plus a bias table to out. */
void voice_decode_reflection_angles(f32 sel, s32 *idx, f32 *out, s32 count, DecodeWork *st)
{
    PairCodebook *tabs[4];
    s32 offset;
    f32 *bias;
    f32 **mats;
    f32 *vals;
    f32 *acc;
    Vec2f *src;
    s32 *pos;
    f32 *row;
    f32 sum;
    s32 i;
    s32 j;
    s32 k;
    s32 n;

    vals = st->decoded_values;
    acc = st->predicted_pair;
    if (sel > 0.8f) {
        bias = voice_decode_reflection_strong_bias;
        mats = D_0016F8E8;
        tabs[0] = &voice_decode_reflection_strong_codebook;
    } else {
        bias = voice_decode_reflection_weak_bias;
        mats = D_0016F900;
        tabs[0] = &voice_decode_reflection_weak_codebook;
    }
    tabs[1] = &voice_decode_reflection_second_codebook;
    tabs[2] = &voice_decode_reflection_third_codebook;
    tabs[3] = &voice_decode_reflection_fourth_codebook;
    offset = 0;
    i = 0;
    pos = &offset;
    for (; i < 6; i++) {
        if (i < 4) {
            voice_add_rotated_pairs(tabs, i, &idx[offset], (Vec2f *)&vals[offset]);
        } else {
            src = &voice_decode_late_codebooks[i - 4]->coarse_points[idx[offset]];
            vals[offset] = src->x;
            vals[offset + 1] = src->y;
        }
        n = *pos;
        for (j = 0; j < 2; j++) {
            sum = 0.0f;
            row = mats[i] + j * n;
            for (k = 0; k < n; k++) {
                sum += row[k] * vals[k];
            }
            acc[j] = sum;
        }
        vals[(*pos)++] += acc[0];
        vals[(*pos)++] += acc[1];
    }
    for (i = 0; i < count; i++) {
        out[i] = vals[i] + bias[i];
    }
}
