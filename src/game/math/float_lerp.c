/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

/* Writes *from + t * (*to - *from) to *out. */
void float_lerp(f32 *out, f32 *from, f32 *to, f32 t) {
    f32 temp_f0;

    temp_f0 = *from;
    *out = temp_f0 + (t * (*to - temp_f0));
}
