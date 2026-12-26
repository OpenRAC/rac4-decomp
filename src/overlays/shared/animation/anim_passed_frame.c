#include "common.h"
#include "names/levels.h"

extern f32 moby_compute_anim_time_level();

/* Returns 1 if the given frame was passed in the last step: it lies between the value from
   `moby_compute_anim_time_level` and that value minus half the step at +0x48 (either direction). */
s32 anim_passed_frame(f32 *moby, f32 frame) {
    f32 current = moby_compute_anim_time_level();
    f32 step = moby[0x48 / 4];
    s32 current_fixed;
    s32 target_fixed;
    s32 previous_fixed;
    s32 res;

    target_fixed = (s32)(frame * 4096.0f + 0.5f);
    current_fixed = (s32)(current * 4096.0f + 0.5f);
    previous_fixed = (s32)((current - step * 0.5f) * 4096.0f + 0.5f);

    if (step < 0.0f) {
        if (target_fixed >= current_fixed && target_fixed < previous_fixed) {
            return 1;
        }
        return 0;
    }
    if (current_fixed >= target_fixed && previous_fixed < target_fixed) {
        return 1;
    }
    return 0;
}
