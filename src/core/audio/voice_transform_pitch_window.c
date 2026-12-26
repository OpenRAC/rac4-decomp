/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"
typedef struct Ring Ring;
extern s32 voice_vu_mode[];
extern s32 voice_window_length(f32 frequency);
extern s32 voice_find_attack_offset(void *state, const Ring *ring, s32 position, s32 length, f32 *work);
extern void voice_read_window(const Ring *ring, s32 position, s32 length, void *destination);
extern void voice_scale_vector(const f32 *input, s32 count, f32 scale, f32 *output);
extern void voice_apply_hamming_window(f32 *values, s32 count);
extern void voice_vu_window_fft(const f32 *values, s32 count, s32 order, f32 *real, f32 *imaginary);
extern void voice_prepare_spectrum(const f32 *values, s32 count, s32 order, f32 *real, f32 *imaginary);
/* Picks a window length for the frequency and the best window shift, then windows, scales and
   transforms those samples. */
void voice_transform_pitch_window(void *state, const Ring *ring, f32 *real, f32 *imaginary, s32 *length_out, s32 *offset_out, f32 period)
{
    f32 work[261];
    s32 length = voice_window_length(period);
    s32 offset = voice_find_attack_offset(state, ring, 145, length, work);
    *offset_out = offset;
    voice_read_window(ring, offset + 145, length, work);
    voice_scale_vector(work, length, 2.0f, work);
    voice_apply_hamming_window(work, length);
    if (voice_vu_mode[0] > 0)
        voice_vu_window_fft(work, length, 9, real, imaginary);
    else
        voice_prepare_spectrum(work, length, 9, real, imaginary);
    *length_out = length;
}
