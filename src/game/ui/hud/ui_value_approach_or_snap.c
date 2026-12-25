#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_snap_frames;
extern f32 math_approach_fraction(f32 *value, f32 target, f32 fraction, f32 minimum);

/* Moves a float to its target, at once while the snap counter runs and eased otherwise. Returns
   nonzero if it changed. */
s32 ui_value_approach_or_snap(f32 *value, f32 target)
{
    if (ui_snap_frames != 0) {
        if (*value == target) {
            return 0;
        }
        *value = target;
        return 1;
    }
    return math_approach_fraction(value, target, 0.0f, 0.1f) != 0.0f;
}
