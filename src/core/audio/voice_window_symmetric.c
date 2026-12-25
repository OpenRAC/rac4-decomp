#include "common.h"
#include "names/core.h"

/* Multiplies count values by a symmetric window of which window holds the first half, writing to
   output. */
void voice_window_symmetric(f32 *input, f32 *window, f32 *output, s32 count) {
    s32 temp_t0, temp_v0;
    f32 *var_t1, *var_t2;
    u32 offset;

    temp_t0 = count >> 1;
    offset = ((u32)count << 2) - 4U;
    var_t1 = (f32 *)((u32)input + offset);
    var_t2 = (f32 *)((u32)output + offset);

    temp_v0 = temp_t0;
    temp_t0 -= 1;
    if (temp_v0 > 0) {
        s32 temp_v0_2;
        f32 temp_f0, temp_f0_2, temp_f1;

        do {
            temp_v0_2 = temp_t0;
            temp_f0 = *input;
            temp_t0 -= 1;
            input += 1;
            *output = temp_f0 * *window;
            output += 1;
            temp_f0_2 = *var_t1;
            temp_f1 = *window;
            var_t1 -= 1;
            window += 1;
            *var_t2 = temp_f0_2 * temp_f1;
            var_t2 -= 1;
        } while (temp_v0_2 > 0);
    }
    if (count & 1) {
        *output = *input * *window;
    }
}
