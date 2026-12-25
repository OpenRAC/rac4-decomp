/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

f32 func_00136278(f32);

/* Writes func_00136278 of each of count values from input to output; probably converts reflection
   coefficients to angles. */
void voice_reflection_angles(s32 count, f32 *input, f32 *output) {
    if (count != 0) {
        do {
            *output = func_00136278(*input);
            input++;
            output++;
            count--;
        } while (count != 0);
    }
}
