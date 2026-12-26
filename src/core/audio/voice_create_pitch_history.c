/* cflags: -fno-opt-stack */
#include "common.h"

#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct PitchHistory {
    f32 period;
    s32 f4;
    void *history;
} PitchHistory;

void voice_clear_memory(void *, s32, s32);

extern s32 *(*voice_alloc_view[])(s32, s32);

/* Allocates the pitch history record and its history buffer, clears them and sets the period to
   1000. Returns 1 on failure. */
s32 voice_create_pitch_history(PitchHistory **out) {
    PitchHistory *history;
    void *buffer;

    if (out == 0) {
        return 1;
    }
    *out = 0;
    history = (PitchHistory *)voice_alloc_view[0](1, 0xC);
    if (history == 0) {
        return 1;
    }
    *out = history;
    buffer = voice_alloc_view[0](0xD, 4);
    history->history = buffer;
    if (buffer == 0) {
        return 1;
    }
    history->f4 = 0;
    history->period = 1000.0f;
    voice_clear_memory(buffer, 0, 0x34);
    return 0;
}
