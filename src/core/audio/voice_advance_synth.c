/* cflags: @divpad -fno-opt-stack */
#include "common.h"
#include "names/core.h"

typedef struct {
    void *unk0;
    s32 pad4[2];
    f32 *unkC;
    s32 pad10;
    f32 *unk14;
    f32 *unk18;
    f32 *unk1C;
    f32 *unk20;
    s32 pad24[9];
    f32 unk48;
    f32 unk4C;
    s32 pad50[3];
    s16 unk5C;
    s16 pad5E;
    s32 pad60[2];
    s32 unk68;
} Type1;

extern void voice_make_harmonics(void *arg0, void *arg1, f32 *arg2, f32 *arg3, f32 *arg4,
                   f32 *arg5, f32 *arg6, s32 *arg7, f32 arg8, f32 arg9,
                   f32 arg10, f32 *arg11, s32 *arg12);

/* Synthesizes the next 80 samples of harmonics when due, choosing between two parameter pairs,
   and advances the position in the frame. */
void voice_advance_synth(Type1 *synth, f32 *frame, void *arg2, s32 *sample_count, f32 *arg4, s32 *arg5)
{
    f32 limit = synth->unk48 * 160.0f;
    f32 fraction = synth->unk4C;

    if (fraction <= limit) {
        f32 *p;

        fraction /= limit;
        p = frame + 2;
        if (fraction < 0.75f) {
            p = frame;
        }
        voice_make_harmonics(synth->unk0, arg2, synth->unkC, synth->unk14, synth->unk18, synth->unk1C,
                      synth->unk20, &synth->unk68, p[0], p[1], fraction, arg4, arg5);
        *sample_count += 0x50;
        synth->unk4C += 80.0f;
    }
    if (synth->unk5C == 0 && synth->unk4C > limit) {
        synth->unk4C -= limit;
    }
}
