/* cflags: -fno-opt-stack @divpad */
#include "common.h"
#include "names/pal/core.h"

extern void voice_cosine_window(f32 *values, s32 count, f32 a, f32 b);

/* Sets scale = 2.0f / count and calls `voice_cosine_window`(values, count, scale * 0.54f, scale * 0.46f). */
void voice_apply_hamming_window(f32 *values, s32 count)
{
    f32 scale = 2.0f / (f32)count;

    voice_cosine_window(values, count, scale * 0.54f, scale * 0.46f);
}
