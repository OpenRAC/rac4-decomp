/* cflags: -ffast-math -fno-schedule-insns2 */
#include "common.h"
#include "names/levels.h"

/* Raises the walker body by `amount`, limited to the support height plus 2.5 and at most 1/12 unit
   of offset per call; clears the vertical speed. */
void walker_raise_body(f32 amount, u8 *vars_height, u8 *vars) {
    f32 zero = 0.0f;
    f32 limit;
    f32 target_height;
    f32 height;
    f32 step;

    if (amount <= zero) {
    } else {
        *(f32 *)(vars + 0x20) = zero;
        limit = *(f32 *)(vars + 0x14);
        target_height = *(f32 *)(vars_height + 0x18) + amount;
        limit = limit + 2.5f;
        target_height = (limit < target_height) ? limit : target_height;
        height = *(f32 *)(vars + 0x24);
        if (height < target_height) {
            step = target_height - height;
            step = (step < 0.083333336f) ? step : 0.083333336f;
            *(f32 *)(vars + 0x24) = target_height;
            *(f32 *)(vars + 0x18) += step;
        }
    }
}
