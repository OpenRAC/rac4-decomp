/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"
typedef struct Ring Ring;
extern s32 voice_vu_mode[];
extern f32 D_001A2108[];
extern void voice_read_window(const Ring *ring, s32 position, s32 length, void *destination);
extern void voice_window_symmetric(const f32 *input, const f32 *window, f32 *output, s32 count);
extern f32 func_00148648(const f32 *left, const f32 *right, s32 count);
extern void voice_vu_window_fft(const f32 *values, s32 count, s32 order, f32 *real, f32 *imaginary);
extern void voice_prepare_spectrum(const f32 *values, s32 count, s32 order, f32 *real, f32 *imaginary);
extern f32 func_00148F20(const f32 *real, const f32 *imaginary, void *state);
/* Windows 291 samples, stores their mean energy and returns the period estimated from their
   spectrum. */
f32 voice_measure_period(const Ring *ring, void *state, f32 *energy_out)
{
    f32 work[291];
    f32 real[257];
    f32 imaginary[257];
    voice_read_window(ring, 145, 291, work);
    voice_window_symmetric(work, D_001A2108, work, 291);
    *energy_out = func_00148648(work, work, 291) * (1.0f / 291.0f);
    if (voice_vu_mode[0] > 0)
        voice_vu_window_fft(work, 291, 9, real, imaginary);
    else
        voice_prepare_spectrum(work, 291, 9, real, imaginary);
    return func_00148F20(real, imaginary, state);
}
