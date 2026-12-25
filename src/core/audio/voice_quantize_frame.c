/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
struct Type0 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[4];
    f32 unk10;
    u8 pad14[0x24];
    f32 unk38;
    f32 unk3C;
};
struct Type1 { s32 unk0; s32 unk4; s32 unk8; u8 padC[4]; f32 unk10; };
struct Type2 { s32 unk0; f32 unk4; f32 unk8; f32 unkC; f32 unk10; u8 unk14[0x20]; };
struct Type3 { f32 unk0; f32 unk4; };
extern s32 voice_quantize_gain(f32);
extern s32 voice_quantize_strength(f32, f32, f32);
extern void voice_decode_strength(s32, void *, void *, f32);
extern void func_00149928(void *, void *, s32, f32);
extern s32 voice_quantize_period(f32);
extern f32 func_0014C368(s32);

/* Quantizes one frame of analysis results into codes, writing the decoded values back into the
   frame and saving them as the previous state. */
void voice_quantize_frame(struct Type1 *codes, struct Type0 *history, struct Type2 *frame) {
    s32 temp_v0;
    s32 temp_v0_2;
    struct Type3 *temp_s3 = (struct Type3 *)((u8 *)frame + 8);
    temp_v0 = voice_quantize_strength(history->unk38, frame->unk4, temp_s3->unk4);
    codes->unk4 = temp_v0;
    voice_decode_strength(temp_v0, &frame->unk4, &frame->unkC, history->unk38);
    temp_v0_2 = voice_quantize_period(frame->unk8);
    codes->unk8 = temp_v0_2;
    frame->unk8 = func_0014C368(temp_v0_2);
    codes->unk0 = voice_quantize_gain(frame->unk10);
    func_00149928(&frame->unk14, (u8 *)codes + 0xC, 0xC, temp_s3->unk4);
    history->unk38 = temp_s3->unk4;
    history->unk3C = frame->unk8;
}
