/* cflags: -fno-opt-stack @divpad */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct PitchControls {
    u8 pad0[0x20];
    s16 shift_offset;
    u8 pad22[2];
    f32 shift_scale;
    s16 shift_start;
    u8 pad2A[2];
    f32 f2C;
} PitchControls;

typedef struct EncoderState {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x24];
    f32 previous_strength;
    f32 previous_period;
    u8 pad38[0xC];
    s32 pitch_controls_enabled;
    PitchControls *pitch_controls;
} EncoderState;

typedef struct AnalysisFrame {
    u8 pad0[8];
    f32 pitch[2];
    f32 gain;
    f32 reflection_angles;
} AnalysisFrame;

extern s32 voice_vu_mode[];

extern void voice_measure_peaks(f32 *arg0, f32 *arg1, f32 *spec, f32 *levels, f32 *places, s32 *count, s32 capacity);
extern void voice_build_harmonic_envelope(f32 *arg0, f32 *arg1, f32 *arg2, s32 arg3, f32 *arg4, s32 arg5, f32 arg6);
extern void voice_refine_pitch_from_peaks(s32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 *arg5, s32 arg6, s32 arg7);
extern void voice_interpolate_log_spectrum(f32 *arg0, s32 n, f32 step);
extern void voice_copy_memory(void *destination, const void *source, u32 bytes);
extern void voice_analyze_predictor(f32 *arg0, s32 arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern void voice_reflection_angles(s32 arg0, f32 *arg1, f32 *arg2);
extern void voice_read_window(void *ring, s32 position, s32 length, void *destination);
extern void voice_scale_vector(f32 *src, s32 n, f32 k, f32 *dst);
extern void voice_apply_hamming_window(f32 *values, s32 count);
extern f32 voice_measure_correlation_peak(f32 *arg0, s32 arg1, f32 *arg2, f32 arg3, f32 arg4);
extern f32 voice_smooth_strength(f32 level, f32 value, f32 minimum, f32 speed, f32 target);

/* Measures the spectral peaks, refines the pitch, builds the envelope (with optional frequency
   shift), derives the predictor and updates the strength for one frame. */
void voice_analyze_harmonics(void *arg0, f32 *arg1, f32 *arg2, AnalysisFrame *arg3, EncoderState *arg4, s32 arg5, s32 arg6, s32 *arg7, f32 *arg8)
{
    f32 xbuf[100];
    f32 ybuf[100];
    f32 specbuf[256];
    f32 *x;
    f32 *y;
    f32 *spec;
    f32 out[292];
    f32 tmp[256];
    s32 len;
    s32 n;
    PitchControls *s;
    f32 scale;
    f32 sum0;
    f32 sum1;
    f32 d;
    s32 i;
    s32 k;
    f32 *pitch;

    s32 reduced = voice_vu_mode[0] > 0;
    n = reduced ? 28 : 100;
    x = xbuf;
    y = ybuf;
    spec = specbuf;
    s = arg4->pitch_controls;
    voice_measure_peaks(arg1, arg2, spec, x, y, &len, n);
    pitch = arg3->pitch;
    scale = 512.0f / arg3->pitch[0];
    voice_build_harmonic_envelope(spec, x, y, len, spec, n, scale);
    voice_refine_pitch_from_peaks(&arg4->f8, spec, pitch, &arg3->pitch[1], x, y, len, n);
    voice_interpolate_log_spectrum(spec, 0x100, scale);
    if (arg4->pitch_controls_enabled != 0) {
        sum0 = 0.0f;
        sum1 = 0.0f;
        for (i = 0; i < 256; i++) {
            k = (s32)((f32)i * s->shift_scale) + s->shift_offset;
            if (i >= s->shift_start) {
                if ((u32)k < 256) {
                    tmp[i] = spec[k];
                } else if (k < 256) {
                    tmp[i] = spec[i];
                } else {
                    tmp[i] = spec[255];
                }
            } else {
                tmp[i] = spec[i];
            }
            sum0 += spec[i];
            sum1 += tmp[i];
        }
        d = (sum0 - sum1) * (1.0f / 256.0f);
        for (i = 0; i < 256; i++) {
            tmp[i] += d;
        }
        voice_copy_memory(spec, tmp, 0x100);
    }
    voice_analyze_predictor(spec, 0xC, &arg3->gain, x, y);
    if (arg4->pitch_controls_enabled != 0) {
        s->f2C = 1.0f;
    }
    voice_reflection_angles(0xC, y, &arg3->reflection_angles);
    voice_read_window(arg0, arg6 + 0x91, arg5, out);
    voice_scale_vector(out, arg5, 2.0f, out);
    voice_apply_hamming_window(out, arg5);
    voice_measure_correlation_peak(out, arg5, arg8, pitch[0], 0.0f);
    pitch[1] = voice_smooth_strength(*arg8, pitch[1], arg4->previous_strength, pitch[0], arg4->previous_period);
}
