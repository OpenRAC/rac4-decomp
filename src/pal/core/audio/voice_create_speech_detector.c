/* cflags: -fno-opt-stack @divpad */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct SpeechDetector {
    f32 noise_floor;
    f32 speech_threshold;
    f32 frames_per_ms;
    s16 fC;
    s16 onset_frames;
    s16 hangover_frames;
    s8 warmup_frames;
    s8 above_threshold;
    s8 speech_confirmed;
    s8 gate_open;
} SpeechDetector;

extern void *(*voice_alloc[])(u32 count, u32 bytes);

/* Allocates a 0x18-byte state block into *out and seeds it; returns 0, or 1 on failure. */
s32 voice_create_speech_detector(SpeechDetector **out, s16 count, f32 rate)
{
    SpeechDetector *obj;

    if (out == 0) {
        return 1;
    }
    *out = 0;
    obj = voice_alloc[0](1, 0x18);
    if (obj == 0) {
        return 1;
    }
    *out = obj;
    obj->noise_floor = 5059644.0f;
    obj->speech_threshold = 15636450.0f;
    obj->frames_per_ms = rate * 0.001f / count;
    obj->warmup_frames = -2;
    obj->hangover_frames = 0;
    obj->above_threshold = 0;
    obj->speech_confirmed = 0;
    obj->gate_open = 0;
    obj->onset_frames = 0;
    return 0;
}
