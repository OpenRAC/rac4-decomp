/* cflags: -fno-opt-stack -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct PairCodebook {
    s32 coarse_count;
    f32 *coarse_points;
    f32 *rotations;
    s32 fine_count;
    f32 *fine_points;
    f32 *special_fine_points;
    s32 special_count;
    s32 *special_indices;
} PairCodebook;

extern s32 voice_vu_mode[];
extern f32 *D_0016F828[];
extern f32 *D_0016F840[];
extern PairCodebook *voice_encode_late_codebooks[];
extern f32 voice_reflection_strong_bias[];
extern f32 voice_reflection_weak_bias[];
extern PairCodebook voice_reflection_strong_codebook;
extern PairCodebook voice_reflection_weak_codebook;
extern PairCodebook voice_reflection_second_codebook;
extern PairCodebook voice_reflection_third_codebook;
extern PairCodebook voice_reflection_fourth_codebook;

extern void voice_multiply_table_rows(f32 *a, s32 n, f32 *tab, f32 *out, s32 rows);
extern void voice_quantize_value_pair(s32 *codes, f32 *point, s32 candidates, s32 coarseCount, const f32 *coarse,
                          const f32 *rotation, s32 fineCount, const f32 *regular,
                          const f32 *special, s32 specialCount, const s32 *list);
extern s32 voice_nearest_pair(f32 *arg0, f32 *arg1, s32 arg2);
extern void voice_read_pair(u32 arg0, f32 *arg1, u32 arg2, f32 *arg3);

/* Encodes count values as index pairs in six stages, each stage removing a 2x(n) matrix product of
 * the values coded so far, then writes the decoded values plus a bias table back to values. */
void voice_quantize_reflection_angles(f32 *values, s32 *idx, s32 count, f32 sel)
{
    f32 vals[12];
    f32 acc[2];
    PairCodebook *tabs[4];
    PairCodebook *table;
    f32 *bias;
    f32 **mats;
    s32 candidates;
    s32 code;
    s32 i;
    s32 n;

    candidates = 2;
    switch (voice_vu_mode[0] > 0) {
    case 0:
        break;
    default:
        candidates = 1;
        break;
    }
    if (sel > 0.8f) {
        bias = voice_reflection_strong_bias;
        mats = D_0016F828;
        tabs[0] = &voice_reflection_strong_codebook;
    } else {
        bias = voice_reflection_weak_bias;
        mats = D_0016F840;
        tabs[0] = &voice_reflection_weak_codebook;
    }
    tabs[1] = &voice_reflection_second_codebook;
    tabs[2] = &voice_reflection_third_codebook;
    tabs[3] = &voice_reflection_fourth_codebook;
    for (i = 0; i < count; i++) {
        vals[i] = values[i] - bias[i];
    }
    n = 0;
    for (i = 0; i < 6; i++) {
        voice_multiply_table_rows(vals, n, mats[i], acc, 2);
        vals[n] -= acc[0];
        vals[n + 1] -= acc[1];
        if (i < 4) {
            table = tabs[i];
            voice_quantize_value_pair(&idx[n], &vals[n], candidates, table->coarse_count, table->coarse_points, table->rotations,
                          table->fine_count, table->fine_points, table->special_fine_points, table->special_count, table->special_indices);
        } else {
            code = voice_nearest_pair(&vals[n], voice_encode_late_codebooks[i - 4]->coarse_points, voice_encode_late_codebooks[i - 4]->coarse_count);
            idx[n] = code;
            idx[n + 1] = 0;
            voice_read_pair(code, voice_encode_late_codebooks[i - 4]->coarse_points, voice_encode_late_codebooks[i - 4]->coarse_count, &vals[n]);
        }
        vals[n++] += acc[0];
        vals[n++] += acc[1];
    }
    for (i = 0; i < count; i++) {
        values[i] = vals[i] + bias[i];
    }
}
