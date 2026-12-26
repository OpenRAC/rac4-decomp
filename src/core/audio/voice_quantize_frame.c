/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
struct QuantizerHistory {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[4];
    f32 unk10;
    u8 pad14[0x24];
    f32 previous_strength;
    f32 previous_period;
};
struct FrameCodes { s32 gain_code; s32 strength_code; s32 period_code; u8 padC[4]; f32 unk10; };
struct AnalysisFrame { s32 unk0; f32 mid_strength; f32 period; f32 strength; f32 gain; u8 reflection_angles[0x20]; };
struct PitchStrength { f32 period; f32 strength; };
extern s32 voice_quantize_gain(f32);
extern s32 voice_quantize_strength(f32, f32, f32);
extern void voice_decode_strength(s32, void *, void *, f32);
extern void voice_quantize_reflection_angles(void *, void *, s32, f32);
extern s32 voice_quantize_period(f32);
extern f32 voice_decode_period(s32);

/* Quantizes one frame of analysis results into codes, writing the decoded values back into the
   frame and saving them as the previous state. */
void voice_quantize_frame(struct FrameCodes *codes, struct QuantizerHistory *history, struct AnalysisFrame *frame) {
    s32 temp_v0;
    s32 temp_v0_2;
    struct PitchStrength *temp_s3 = (struct PitchStrength *)((u8 *)frame + 8);
    temp_v0 = voice_quantize_strength(history->previous_strength, frame->mid_strength, temp_s3->strength);
    codes->strength_code = temp_v0;
    voice_decode_strength(temp_v0, &frame->mid_strength, &frame->strength, history->previous_strength);
    temp_v0_2 = voice_quantize_period(frame->period);
    codes->period_code = temp_v0_2;
    frame->period = voice_decode_period(temp_v0_2);
    codes->gain_code = voice_quantize_gain(frame->gain);
    voice_quantize_reflection_angles(&frame->reflection_angles, (u8 *)codes + 0xC, 0xC, temp_s3->strength);
    history->previous_strength = temp_s3->strength;
    history->previous_period = frame->period;
}
