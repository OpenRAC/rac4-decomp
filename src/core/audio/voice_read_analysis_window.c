/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

typedef struct {
    s32 count;
    s32 cursor;
    const f32 *values;
} Ring;

extern void voice_apply_hamming_window(f32 *values, s32 count);
extern void voice_read_window(const Ring *ring, s32 position, s32 length, void *destination);
extern s32 voice_window_length(f32 quality);

/* Stores the length selected by quality, copies that window, and processes it. */
void voice_read_analysis_window(const Ring *ring, f32 *destination, s32 *length, s32 position, f32 quality)
{
    s32 count = voice_window_length(quality);

    *length = count;
    voice_read_window(ring, position, count, destination);
    voice_apply_hamming_window(destination, *length);
}
