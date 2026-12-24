/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern f32 func_00453B10(f32, f32);
extern f32 func_00453940(f32);

/* Bobs a position up and down with a sine wave: with a positive base z is set to base plus the wave, else it moves by the change in the wave. */
void func_004795E0(vu0_q *position, f32 *phase, f32 *offset, f32 amplitude, f32 step, f32 base) {
    if (base > 0.0f) {
        f32 height;

        *phase = func_00453B10(*phase, step);
        height = func_00453940(*phase) * amplitude + base;
        *position = vu0_set_z(*position, vu0_float_x(height));
    } else {
        *phase = func_00453B10(*phase, step);
        *position = vu0_sub_z(*position, vu0_load_x(*offset));
        *offset = func_00453940(*phase) * amplitude;
        *position = vu0_add_z(*position, vu0_float_x(*offset));
    }
}
