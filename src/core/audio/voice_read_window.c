/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
typedef struct {
    s32 count;
    s32 cursor;
    const f32 *values;
} Ring;
extern s32 voice_wrap_index(s32 offset, s32 cursor, s32 count);
extern void voice_copy_memory(void *destination, const void *source, u32 bytes);
/* Copies length samples centered on position samples before the ring cursor into destination,
   wrapping at the end. */
void voice_read_window(const Ring *ring, s32 position, s32 length, void *destination)
{
    s32 half = (s32)((u32)length + 1u) >> 1;
    s32 offset = (s32)(0u - ((u32)position + (u32)half));
    s32 count = ring->count;
    s32 cursor = ring->cursor;
    const f32 *values = ring->values;
    s32 start = voice_wrap_index(offset, cursor, count);
    s32 available = (s32)((u32)count - (u32)start);
    if (available >= length) {
        voice_copy_memory(destination, (const void *)((u32)values + (u32)start * 4u), (u32)length * 4u);
    } else {
        u32 bytes = (u32)available * 4u;
        voice_copy_memory(destination, (const void *)((u32)values + (u32)start * 4u), bytes);
        voice_copy_memory((void *)((u32)destination + bytes), values,
                      ((u32)length - (u32)available) * 4u);
    }
}
