/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

/* Fits a parabola through three samples, returns the offset of its vertex from the middle one
   and writes its height to height. */
f32 voice_parabolic_peak(f32 *height, f32 left, f32 middle, f32 right) {
    f32 temp_f2;
    f32 temp_f3;
    f32 offset;

    temp_f2 = ((left + right) * 0.5f) - middle;
    temp_f3 = (right - left) * 0.5f;
    if (temp_f2 != 0.0f) {
        offset = -temp_f3 / (2.0f * temp_f2);
    } else {
        offset = 0.0f;
    }
    *height = (((temp_f2 * offset) + temp_f3) * offset) + middle;
    return offset;
}
