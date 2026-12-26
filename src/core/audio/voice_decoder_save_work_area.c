#include "common.h"
#include "names/core.h"

typedef struct VoiceDecoderHandle {
    u8 f00[0x1C];
    s32 *synth;
} VoiceDecoderHandle;

typedef struct SynthWorkRefs {
    u8 f00[0x04];
    s32 saved_work;
    s32 work_area;
} SynthWorkRefs;

extern void voice_copy_memory(s32, s32, s32);

/* Calls `voice_copy_memory` with two fields of the object at offset 0x1C and the constant 0x3210. */
void voice_decoder_save_work_area(VoiceDecoderHandle *arg0) {
    SynthWorkRefs *temp;

    temp = arg0->synth;
    voice_copy_memory(temp->saved_work, temp->work_area, 0x3210);
}
