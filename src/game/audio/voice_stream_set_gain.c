/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0x20];
    f32 gain;
} Entry;

extern Entry *voice_stream_from_handle(s64 handle);

/* Sets the gain of the voice stream with this handle, capped at 1.0; returns 0 if the handle is
   stale. */
s32 voice_stream_set_gain(void *unused, s64 handle, f32 gain)
{
    s32 result = 0;
    Entry *slot = voice_stream_from_handle(handle);

    if (slot != NULL) {
        slot->gain = gain > 1.0f ? 1.0f : gain;
        result = 1;
    }
    return result;
}
