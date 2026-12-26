/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern f32 angle_add(f32, f32);
extern f32 math_sin(f32);

/* Bobs a position up and down with a sine wave: with a positive base z is set to base plus the wave, else it moves by the change in the wave. */
void position_update_sine_bob(vu0_q *position, f32 *phase, f32 *offset, f32 amplitude, f32 step, f32 base) {
    if (base > 0.0f) {
        f32 height;

        *phase = angle_add(*phase, step);
        height = math_sin(*phase) * amplitude + base;
        *position = vu0_set_z(*position, vu0_float_x(height));
    } else {
        *phase = angle_add(*phase, step);
        *position = vu0_sub_z(*position, vu0_load_x(*offset));
        *offset = math_sin(*phase) * amplitude;
        *position = vu0_add_z(*position, vu0_float_x(*offset));
    }
}
