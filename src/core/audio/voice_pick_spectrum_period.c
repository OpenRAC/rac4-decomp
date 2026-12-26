/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
extern void voice_complex_energy(f32 *arg0, f32 *arg1, s32 arg2, f32 *arg3);
extern void voice_find_peak(f32 *arg0, s32 arg1, s32 *arg2, f32 *arg3);
extern s32 voice_energy_band_limit(f32 *values, s32 count);
extern void voice_select_spectral_peaks(f32 *values, s32 count, f32 *peaks, s32 *peak_count, f32 scale);
extern f32 voice_map_bin_energy(f32 value);
extern s32 voice_search_period_candidates(f32 *values, s32 count, f32 *peaks, s32 peak_count, f32 *candidates, f32 *weights,
                         s32 *choice, f32 x, f32 y);
extern s32 voice_limit_harmonic_bins(s32 arg0, f32 fparg0);
extern f32 voice_harmonic_fit(const f32 *real, const f32 *imaginary, s32 length, f32 frequency);
extern s32 voice_choose_pitch_candidate(f32 *arg0, s32 arg1, s32 arg2);
extern void voice_save_pitch(f32 *a0, f32 f12, f32 f13);

/* Builds 92 power bins, scales them by 1/peak, scores the candidates, stores the choice in state and returns it. */
f32 voice_pick_spectrum_period(const f32 *real, const f32 *imaginary, void *state)
{
    f32 spectrum[92];
    f32 weights[4];
    f32 candidates[4];
    f32 scores[4];
    f32 peaks[48];
    s32 i;
    f32 peak;
    s32 peak_count;
    s32 choice;
    s32 count;
    s32 found;
    f32 result;

    voice_complex_energy((f32 *)real, (f32 *)imaginary, 92, spectrum);
    voice_find_peak(spectrum, 92, &i, &peak);
    count = voice_energy_band_limit(spectrum, 86);
    voice_select_spectral_peaks(spectrum, count, peaks, &peak_count, peak);
    if (peak > 0.0f) {
        peak = 1.0f / peak;
    }
    for (i = count - 1; i >= 0; i--) {
        spectrum[i] *= peak;
        spectrum[i] = voice_map_bin_energy(spectrum[i]);
    }
    found = voice_search_period_candidates(spectrum, count, peaks, peak_count, candidates, weights, &choice,
                          ((f32 *)state)[0], ((f32 *)state)[1]);
    count = voice_limit_harmonic_bins(count, candidates[found - 1]);
    for (i = found - 1; i >= 0; i--) {
        scores[i] = voice_harmonic_fit(real, imaginary, count, candidates[i]);
    }
    choice = voice_choose_pitch_candidate(scores, found, choice);
    result = candidates[choice];
    voice_save_pitch(state, result, weights[choice]);
    return result;
}
