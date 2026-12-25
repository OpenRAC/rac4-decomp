/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

/* Returns 1 - (1 - t) squared. */
f32 math_ease_out_quad(f32 t) {
    f32 inverse;

    inverse = 1.0f - t;
    return 1.0f - (inverse * inverse);
}
