/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

/* Multiplies count values of values by scale into out. */
void voice_scale_vector(f32 *values, s32 count, f32 scale, f32 *out) {
    while (count-- > 0) {
        *out++ = *values++ * scale;
    }
}
