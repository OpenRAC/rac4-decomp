/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    f32 f0;
    s32 f4;
} Record;

extern void *(*voice_alloc[])(u32 count, u32 bytes);

/* Allocate an 8-byte record through `voice_alloc`[0], store it to *out and set it to {100.0f, 0}; return 1 if the allocation fails. */
s32 voice_create_pitch_tracker(Record **out)
{
    Record *record = voice_alloc[0](1, 8);

    *out = record;
    if (record == 0) {
        return 1;
    }
    record->f0 = 100.0f;
    (*out)->f4 = 0;
    return 0;
}
