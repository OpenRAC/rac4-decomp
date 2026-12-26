/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern float func_00135770(float x);
extern char voice_codec_version_string[];

typedef struct VoiceCodecInfo {
    u16 f0;
    char name[13];
    u8 unkF[0x19];
    s64 f28;
    s64 f30;
    u16 sample_rate;
    u16 sample_bits;
    u16 frame_samples;
    u16 f3E;
    u16 f40;
    u8 unk42[6];
    s64 bit_rate;
    s64 f50;
    s64 f58;
    s64 frame_bits;
    u16 f68;
    u16 f6A;
} VoiceCodecInfo;

/* Returns 0x181A for null p; else stores 4, string `voice_codec_version_string`, constants and f68 = func_00135770(145/160), f6A = f68 * 160 - 145. */
s32 voice_get_codec_info(VoiceCodecInfo *p) {
    if (p == 0) {
        return 0x181A;
    }
    p->f0 = 4;
    __builtin_memcpy(p->name, voice_codec_version_string, 13);
    p->f28 = 100;
    p->f30 = 3000;
    p->sample_rate = 8000;
    p->f50 = 64;
    p->f58 = 64;
    p->frame_bits = 64;
    p->sample_bits = 16;
    p->frame_samples = 160;
    p->bit_rate = 3200;
    p->f68 = (s32)func_00135770(145.0f / 160.0f);
    p->f3E = 1;
    p->f40 = 1;
    p->f6A = p->f68 * 160 - 145;
    return 0;
}
