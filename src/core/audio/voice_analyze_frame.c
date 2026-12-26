/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 voice_vu_reload_program(void);
extern void voice_append_samples(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void voice_interpolate_frame(void *arg1, void *arg2, s32 arg3, s16 arg4, f32 arg6, s32 arg5);
extern s32 voice_update_activity(void *state, f32 pitch, f32 strength);
extern f32 voice_measure_period(void *ring, void *state, f32 *energy_out);
extern void voice_transform_pitch_window(void *state, void *ring, f32 *real, f32 *imaginary, s32 *length_out, s32 *offset_out, f32 frequency);
extern void voice_analyze_harmonics(void *arg0, f32 *arg1, f32 *arg2, void *arg3, void *arg4, s32 arg5, s32 arg6, s32 *arg7, f32 *arg8);
extern void voice_apply_pitch_controls(s32 arg0, f32 *arg1, f32 *arg2);
extern f32 voice_analysis_samples[];
extern f32 voice_spectrum_real[];
extern f32 voice_spectrum_imaginary[];

/* Appends 160 input samples to the history, measures the period and spectrum and fills the frame
   parameters; returns 1 when the encoder is disabled. */
s32 voice_analyze_frame(s16 *samples, u8 *encoder, u8 *frame)
{
    s32 sp10;
    s32 sp14;
    s32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp24;
    s32 sp28;
    u8 *p2C;
    s32 *p10;
    s32 *p14;
    s32 *sp2C;
    f32 *sp30;
    f32 *var_a0;
    f32 temp_f0;
    s16 *var_s0;
    s16 temp_v0;
    void *temp_s4;
    u8 *temp_s3;
    s32 temp_v1;
    s32 var_a1;

    var_s0 = samples;
    temp_s3 = frame + 8;
    temp_s4 = *(void **)encoder;
    sp28 = *(s32 *)(encoder + 0x48);
    sp18 = 0;
    sp14 = 0;
    voice_vu_reload_program();
    if (!(*(s32 *)(encoder + 0x28) & *(s32 *)(encoder + 0x20))) {
        return 1;
    }
    var_a1 = 0x9F;
    var_a0 = voice_analysis_samples;
    p2C = encoder + 0x2C;
    p10 = &sp10;
    p14 = &sp14;
    sp2C = &sp18;
    sp30 = &sp1C;
    do {
        temp_v0 = *var_s0;
        temp_v1 = var_a1;
        var_s0 += 1;
        var_a1 -= 1;
        *var_a0 = (f32) temp_v0;
        var_a0 += 1;
    } while (temp_v1 > 0);
    voice_append_samples(temp_s4, 0, 0xA0, (s32)voice_analysis_samples);
    temp_f0 = voice_measure_period(temp_s4, *(void **)(encoder + 0x10), p2C);
    *(f32 *)temp_s3 = temp_f0;
    voice_transform_pitch_window(*(void **)(encoder + 0x18), temp_s4, voice_spectrum_real, voice_spectrum_imaginary, p10, p14, temp_f0);
    voice_analyze_harmonics(temp_s4, voice_spectrum_real, voice_spectrum_imaginary, frame, encoder, sp10, sp14, sp2C, sp30);
    voice_interpolate_frame(encoder, frame, 0xE1, *(s16 *)(encoder + 0x28), sp1C, sp18);
    *(f32 *)(encoder + 0x34) = *(f32 *)temp_s3;
    *(f32 *)(encoder + 0x30) = *(f32 *)(temp_s3 + 4);
    *(s32 *)(encoder + 0x24) = *(s32 *)(encoder + 0x28);
    if (*(void **)(encoder + 0x4C) != 0) {
        voice_update_activity(*(void **)(encoder + 0x4C), *(f32 *)(encoder + 0x2C), *(f32 *)(temp_s3 + 4));
    }
    if (*(s32 *)(encoder + 0x44) != 0) {
        sp20 = *(f32 *)(temp_s3 + 4);
        sp24 = *(f32 *)temp_s3;
        voice_apply_pitch_controls(sp28, &sp20, &sp24);
        *(f32 *)temp_s3 = sp24;
        *(f32 *)(temp_s3 + 4) = sp20;
    }
    return 0;
}
