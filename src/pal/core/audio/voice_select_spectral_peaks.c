/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/pal/core.h"

f32 func_00135770(f32);
void voice_find_local_peaks(const f32 *values, s32 first, s32 end, s32 capacity, s32 *positions, s32 *count_out);
void voice_spectrum_correlation(f32 *arg0, s32 arg1, f32 *arg2, s32 arg3);
void voice_levinson_durbin(f32 *, s32, f32 *, f32 *, f32 *);
void voice_weight_predictor(f32 *arg0, f32 *arg1, u32 arg2, f32 fparg0);
void voice_prediction_power(f32 *, s32, f32 *, s32);

/* Keeps peaks among the first arg1 energy bins that lie above both a predicted envelope floor
   and a fraction of the peak level peak_level, ends the list with 0x7FFF and writes the count. */
void voice_select_spectral_peaks(f32 *energy, s32 bins, s32 *indices, s32 *peak_count, f32 peak_level) {
    f32 coef[8];
    f32 corr[8];
    f32 reflection[8];
    f32 envelope[88];
    f32 residual;
    s32 order;
    s32 count;
    s32 i;

    voice_find_local_peaks(energy, 0, 0x57, 0x2B, indices, peak_count);
    order = func_00135770((f32)bins * 5.0f / 86.0f);
    if (order > 7) {
        order = 7;
    }
    voice_spectrum_correlation(energy, bins, corr, order);
    corr[0] *= 1.0000009536743164f;
    voice_levinson_durbin(corr, order, coef, reflection, &residual);
    voice_weight_predictor(coef, coef, order, 0.98f);
    voice_prediction_power(coef, order, envelope, bins);
    residual *= 0.2f;
    peak_level *= 0.00065536f;
    count = 0;
    for (i = 0; i < *peak_count; i++) {
        s32 k = indices[i];

        if (k < bins && residual <= energy[k] * envelope[k] && peak_level < energy[k]) {
            indices[count] = k;
            count++;
        }
    }
    indices[count] = 0x7FFF;
    indices[count + 1] = 0x7FFF;
    indices[count + 2] = 0x7FFF;
    indices[count + 3] = 0x7FFF;
    *peak_count = count;
}
