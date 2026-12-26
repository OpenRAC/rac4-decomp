#include "common.h"
#include "names/levels.h"

extern f32 func_L00_005E9F38(f32 *, f32 *, f32, f32, f32, f32);

/* Eases the ride height offset at +0x18 toward `target` and lowers the current height at +0x24 to the
   ground height plus the offset. Returns 0 if already there. */
s32 walker_set_ride_height(f32 target, void *unused, u8 *vars, f32 max_speed, f32 accel) {
    f32 sum;

    if (target == *(f32 *)(vars + 0x18)) {
        return 0;
    }
    func_L00_005E9F38((f32 *)(vars + 0x18), (f32 *)(vars + 0x20), target, accel, accel, max_speed);
    sum = *(f32 *)(vars + 0x14) + *(f32 *)(vars + 0x18);
    if (sum < *(f32 *)(vars + 0x24)) {
        *(f32 *)(vars + 0x24) = sum;
    }
    return 1;
}
