/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

extern void voice_copy_memory(s32, s32, s32);
extern s32 voice_wrap_index(s32 arg0, s32 arg1, s32 arg2);

/* Copies arg2 words from source into the ring at offset arg1 from the cursor, wrapping at the end,
   then advances the cursor. */
void voice_append_samples(s32 *ring, s32 offset, s32 count, s32 source) {
    s32 capacity = ring[0];
    s32 cursor = ring[1];
    s32 data = ring[2];
    s32 start = voice_wrap_index(offset, cursor, capacity);
    s32 available = capacity - start;

    if (available >= count) {
        voice_copy_memory(data + start * 4, source, count * 4);
    } else {
        voice_copy_memory(data + start * 4, source, available * 4);
        voice_copy_memory(data, source + available * 4, (count - available) * 4);
    }
    ring[1] = voice_wrap_index(count, cursor, capacity);
}
