/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

/* Returns the cubic curve value at t between a1 and a2 with the neighbors a0 and a3. */
f32 cubic_hermite_scalar(f32 a0, f32 a1, f32 a2, f32 a3, f32 t) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f3;

    temp_f1 = a0 - a1;
    temp_f3 = t * t;
    temp_f0 = (a3 - a2) - temp_f1;
    return (temp_f0 * (temp_f3 * t)) + ((temp_f1 - temp_f0) * temp_f3) + ((a2 - a0) * t) + a1;
}
